#include "Server.h"
#include "ActionPrompt.h"
#include "ActionDiscovery.h"
#include "ActionResource.h"
#include "ActionTool.h"
#include "DataCommon.h"
#include "JsonRPC.h"
#include "Transport.h"
#include "ServerTransport.h"
#include "PathChecker.h"

using namespace ThorsAnvil::Nisse::MCP;

const Data::MapJSONObject    ServerType::Tool::defaultArguments;

template<typename R, typename T>
std::optional<R> Server::buildCapability(ServerArgs const& args, std::vector<T*> const& data)
{
    return data.empty()
        ? std::optional<R>{}
        : R{.listChanged = args.promptUpdateNotify};
}

Server::Server(ServerArgs&& inArgs, Transport& transport)
    : Reactor{transport}
    , args{std::move(inArgs)}
    , transport{transport}
{
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    if (args.supported.size() == 0) {
        args.supported.emplace_back(Version::v2026_07_28);
    }
    std::sort(std::begin(args.supported), std::end(args.supported));

    addAction<Action::DiscoverRequest>([&](Data::RequestParams&& /*param*/, ActionTransport<Action::DiscoverRequest>& transport)
    {
        static Data::DiscoverResult    result
        {
            .resultType         = Data::ResultType::complete,
            .supportedVersions  = args.supported,
            .capabilities       = {
                .prompts = buildCapability<Data::Capability>(args, prompts),
                .tools = buildCapability<Data::Capability>(args, tools),
                .resources = buildCapability<Data::CapabilityResource>(args, resources)
            },
            ._meta              = Data::ResultMetaObject{
                .serverInfo = Data::Implementation{
                    .name = args.name,
                    .version = args.version
                }
            },
            .instructions       = args.instructions,
            .ttlMs              = args.ttlMs,
            .cacheScope         = Data::CacheScope::Public
        };
        transport.sendResponse(result);
    });

    addAction<Action::PromptList>([&](Data::PaginatedRequestParams&& param, ActionTransport<Action::PromptList>& transport)
    {
        transport.sendResponse(getList<Action::PromptList, ServerType::Prompt>(param, prompts));
    });
    addAction<Action::ToolList>([&](Data::PaginatedRequestParams&& param, ActionTransport<Action::ToolList>& transport)
    {
        transport.sendResponse(getList<Action::ToolList, ServerType::Tool>(param, tools));
    });
    addAction<Action::ResourceList>([&](Data::PaginatedRequestParams&& param, ActionTransport<Action::ResourceList>& transport)
    {
        transport.sendResponse(getList<Action::ResourceList, ServerType::Resource>(param, resources));
    });
    addAction<Action::ResourceTemplatesList>([&](Data::PaginatedRequestParams&& param, ActionTransport<Action::ResourceTemplatesList>& transport)
    {
        transport.sendResponse(getList<Action::ResourceTemplatesList, ServerType::Resource>(param, resTemplates));
    });

    addAction<Action::PromptGet>([&](Data::GetPromptRequestParams&& param, ActionTransport<Action::PromptGet>& transport)
    {
        auto find = std::find_if(std::begin(prompts), std::end(prompts), [&](ServerType::Prompt const* prompt){return prompt->name == param.name;});
        if (find == std::end(prompts)) {
            throw MCP::MCPInvalidParam{"Unknown Prompt: no_such_promp"sv, LogInfoInternal{"me", param.name}};
        }
        ServerType::Prompt&         prompt = *(*find);
        transport.sendResponse(Data::GetPromptResult{{}, Data::ResultType::complete, prompt.description, prompt.execute(param.arguments.value())});
    });
    addAction<Action::ResourceRead>([&](Data::ReadResourceRequestParams&& param, ActionTransport<Action::ResourceRead>& transport)
    {
        TemplateValueMap    values;
        // TODO: Add session info to values.
        //       Potentially add other values as well.
        //       Environment and header information would be a good idea.
        //       Template Resource will add PathMatch place holders here.

        auto find = std::find_if(std::begin(resources), std::end(resources), [&param, &values](auto const& res){return res->checkEqual(param.uri, values);});
        if (find == std::end(resources)) {
            find = std::find_if(std::begin(resTemplates), std::end(resTemplates), [&param, &values](auto const& res){return res->checkEqual(param.uri, values);});
            if (find == std::end(resTemplates)) {
                throw MCP::MCPInvalidParam{"Resource not found"sv, LogInfoInternal{"me", param.uri}};
            }
        }

        ServerType::Resource&           resource = *(*find);
        SimpleServerResourceTransport   resourceTransport;
        resource.getResource(resourceTransport, values);
        transport.sendResponse(Data::ReadResourceResult{{}, Data::ResultType::complete, 60000, Data::CacheScope::Public, std::move(resourceTransport).getContent()});
    });
    addAction<Action::ToolCall>([&](Data::CallToolRequestParams&& param, ActionTransport<Action::ToolCall>& transport)
    {
        auto find = std::find_if(std::begin(tools), std::end(tools), [&param](auto const& tool){return param.name == tool->name;});
        if (find == std::end(tools)) {
            throw MCP::MCPInvalidParam{"Tool not found"sv, LogInfoInternal{"me", param.name}};
        }

        ServerType::Tool&           tool = *(*find);
        ServerToolTransport         toolTransport{transport};
        // TODO: Need to add session information to the arguments that go to the tool.
        //       Environment and header information would be a good idea.
        // TODO: Extracting values from the arguments object is a pain. Need to improve the interface.
        //       See any of the tool types in the Everything Server.
        tool.callTool(transport, toolTransport, param.arguments);
        if (toolTransport.isOk()) {
            transport.sendResponse(Data::CallToolResult<std::optional<int>>{{}, Data::ResultType::complete, std::move(toolTransport).getContent(), {}, {}});
        }
    });

}

void Server::addPrompt(ServerType::Prompt& prompt)
{
    prompts.emplace_back(&prompt);
    if (args.promptUpdateNotify && isRunning()) {
        transport.sendNotification<Action::PromptListChangedNotification>(Data::NotificationParams{});
    }
}

void Server::addTool(ServerType::Tool& tool)
{
    tools.emplace_back(&tool);
    if (args.promptUpdateNotify && isRunning()) {
        transport.sendNotification<Action::PromptListChangedNotification>(Data::NotificationParams{});
    }
}

void Server::addResource(ServerType::Resource& resource)
{
    std::vector<ServerType::Resource*>& dst = !resource.isTemplate() ? resources : resTemplates;

    dst.emplace_back(&resource);
    if (args.resourceUpdateNotify && isRunning()) {
        transport.sendNotification<Action::ResourceListChangedNotification>(Data::NotificationParams{});
    }
}

void ServerType::Tool::callTool(ActionTransport<Action::ToolCall>& transport, ServerToolTransport& toolTransport, Data::OptMapJSONObject const& inputArguments)
{
    Data::MapJSONObject const&          arguments = inputArguments.has_value() ? inputArguments.value() : defaultArguments;
    try
    {
        this->call(toolTransport, arguments);
    }
    catch (std::exception const& e)
    {
        transport.sendResponse(Data::CallToolResult<std::optional<int>>
        {
            ._meta              = {},
            .resultType         = Data::ResultType::complete,
            .content            = {Data::TextContent{.text = std::format("Tool Exception: {}", e.what())}},
            .structuredContent  = {},
            .isError            = true
        });
    }
    catch (...)
    {
        transport.sendResponse<Data::CallToolResult<std::optional<int>>>(
        {
            ._meta              = {},
            .resultType         = Data::ResultType::complete,
            .content            = {Data::TextContent{.text = "Tool Exception: Unknown"}},
            .structuredContent  = {},
            .isError            = true
        });
    }
}

ServerType::Resource::Resource(std::string_view uriParam)
{
    PathChecker   pathChecker{uriParam};

    if (!pathChecker.isTemplate()) {
        pathMatcher = [uriName = std::string{uriParam}](std::string_view uri, TemplateValueMap&) {return uriName == uri;};
        aTemplate = false;
        uri = uriParam;
        uriTemplate = {};
    }
    else {
        pathMatcher = [pathChecker = std::move(pathChecker)](std::string_view uri, TemplateValueMap& valueMap) {return pathChecker.match(uri, valueMap);};
        aTemplate = true;
        uri = {};
        uriTemplate = uriParam;
    }
}
