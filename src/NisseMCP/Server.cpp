#include "Server.h"
#include "JsonPrompt.h"
#include "JsonCommon.h"
#include "JsonDiscovery.h"
#include "JsonResource.h"
#include "JsonTool.h"
#include "JsonRPC.h"
#include "Transport.h"
#include "ServerTransport.h"
#include "PathChecker.h"

using namespace ThorsAnvil::Nisse::MCP;

const Json::MapJSONObject    ServerType::Tool::defaultArguments;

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

    addAction<Json::DiscoverRequest>([&](Json::RequestParams&& /*param*/, ActionTransport<Json::DiscoverRequest>& transport)
    {
        static Json::DiscoverResult    result
        {
            .resultType         = Json::ResultType::complete,
            .supportedVersions  = args.supported,
            .capabilities       = {
                .prompts = buildCapability<Json::Capability>(args, prompts),
                .tools = buildCapability<Json::Capability>(args, tools),
                .resources = buildCapability<Json::CapabilityResource>(args, resources)
            },
            ._meta              = Json::ResultMetaObject{
                .serverInfo = Json::Implementation{
                    .name = args.name,
                    .version = args.version
                }
            },
            .instructions       = args.instructions,
            .ttlMs              = args.ttlMs,
            .cacheScope         = Json::CacheScope::Public
        };
        transport.sendResponse(result);
    });

    addAction<Json::PromptList>([&](Json::PaginatedRequestParams&& param, ActionTransport<Json::PromptList>& transport)
    {
        transport.sendResponse(getList<Json::PromptList, ServerType::Prompt>(param, prompts));
    });
    addAction<Json::ToolList>([&](Json::PaginatedRequestParams&& param, ActionTransport<Json::ToolList>& transport)
    {
        transport.sendResponse(getList<Json::ToolList, ServerType::Tool>(param, tools));
    });
    addAction<Json::ResourceList>([&](Json::PaginatedRequestParams&& param, ActionTransport<Json::ResourceList>& transport)
    {
        transport.sendResponse(getList<Json::ResourceList, ServerType::Resource>(param, resources));
    });
    addAction<Json::ResourceTemplatesList>([&](Json::PaginatedRequestParams&& param, ActionTransport<Json::ResourceTemplatesList>& transport)
    {
        transport.sendResponse(getList<Json::ResourceTemplatesList, ServerType::Resource>(param, resTemplates));
    });

    addAction<Json::PromptGet>([&](Json::GetPromptRequestParams&& param, ActionTransport<Json::PromptGet>& transport)
    {
        auto find = std::find_if(std::begin(prompts), std::end(prompts), [&](ServerType::Prompt const* prompt){return prompt->name == param.name;});
        if (find == std::end(prompts)) {
            throw MCP::MCPInvalidParam{"Unknown Prompt: no_such_promp"sv, LogInfoInternal{"me", param.name}};
        }
        ServerType::Prompt&         prompt = *(*find);
        transport.sendResponse(Json::GetPromptResult{{}, Json::ResultType::complete, prompt.description, prompt.execute(param.arguments.value())});
    });
    addAction<Json::ResourceRead>([&](Json::ReadResourceRequestParams&& param, ActionTransport<Json::ResourceRead>& transport)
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
        transport.sendResponse(Json::ReadResourceResult{{}, Json::ResultType::complete, 60000, Json::CacheScope::Public, std::move(resourceTransport).getContent()});
    });
    addAction<Json::ToolCall>([&](Json::CallToolRequestParams&& param, ActionTransport<Json::ToolCall>& transport)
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
            transport.sendResponse(Json::CallToolResult<std::optional<int>>{{}, Json::ResultType::complete, std::move(toolTransport).getContent(), {}, {}});
        }
    });

}

void Server::addPrompt(ServerType::Prompt& prompt)
{
    prompts.emplace_back(&prompt);
    if (args.promptUpdateNotify && isRunning()) {
        transport.sendNotification<Json::PromptListChangedNotification>(Json::NotificationParams{});
    }
}

void Server::addTool(ServerType::Tool& tool)
{
    tools.emplace_back(&tool);
    if (args.promptUpdateNotify && isRunning()) {
        transport.sendNotification<Json::PromptListChangedNotification>(Json::NotificationParams{});
    }
}

void Server::addResource(ServerType::Resource& resource)
{
    std::vector<ServerType::Resource*>& dst = !resource.isTemplate() ? resources : resTemplates;

    dst.emplace_back(&resource);
    if (args.resourceUpdateNotify && isRunning()) {
        transport.sendNotification<Json::ResourceListChangedNotification>(Json::NotificationParams{});
    }
}

void ServerType::Tool::callTool(ActionTransport<Json::ToolCall>& transport, ServerToolTransport& toolTransport, Json::OptMapJSONObject const& inputArguments)
{
    Json::MapJSONObject const&          arguments = inputArguments.has_value() ? inputArguments.value() : defaultArguments;
    try
    {
        this->call(toolTransport, arguments);
    }
    catch (std::exception const& e)
    {
        transport.sendResponse(Json::CallToolResult<std::optional<int>>
        {
            ._meta              = {},
            .resultType         = Json::ResultType::complete,
            .content            = {Json::TextContent{.text = std::format("Tool Exception: {}", e.what())}},
            .structuredContent  = {},
            .isError            = true
        });
    }
    catch (...)
    {
        transport.sendResponse<Json::CallToolResult<std::optional<int>>>(
        {
            ._meta              = {},
            .resultType         = Json::ResultType::complete,
            .content            = {Json::TextContent{.text = "Tool Exception: Unknown"}},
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
