#include "Server.h"
#include "JsonPrompt.h"
#include "JsonCommon.h"
#include "JsonRPC.h"
#include "Transport.h"
#include "JsonDiscovery.h"

using namespace ThorsAnvil::Nisse::MCP;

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
                .tools = {},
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
        transport.sendResponse(getList<Json::ResourceTemplatesList, ServerType::ResTemplate>(param, resTemplates));
    });

    addAction<Json::PromptGet>([&](Json::GetPromptRequestParams&& param, ActionTransport<Json::PromptGet>& transport)
    {
        auto find = std::find_if(std::begin(prompts), std::end(prompts), [&](ServerType::Prompt const* prompt){return prompt->name == param.name;});
        if (find == std::end(prompts)) {
            throw MCP::MCPInvalidParam{"Unknown Prompt: no_such_promp"sv, LogInfoInternal{"me", param.name}};
        }
        ServerType::Prompt& prompt = *(*find);
        transport.sendResponse(Json::GetPromptResult{{}, Json::ResultType::complete, prompt.description, prompt.execute(param.arguments.value())});
    });
    addAction<Json::ResourceRead>([&](Json::ReadResourceRequestParams&& param, ActionTransport<Json::ResourceRead>& transport)
    {
        auto find = std::find_if(std::begin(resources), std::end(resources), [&](ServerType::Resource const* resource){return resource->uri == param.uri;});
        if (find == std::end(resources)) {
            throw MCP::MCPInvalidParam{"Resource not found"sv, LogInfoInternal{"me", param.uri}};
        }
        ServerType::Resource& resource = *(*find);
        SimpleResourceReader   resourceReader;
        resource.getResource(resourceReader);
        transport.sendResponse(Json::ReadResourceResult{{}, Json::ResultType::complete, 60000, Json::CacheScope::Public, std::move(resourceReader).getContent()});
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
    resources.emplace_back(&resource);
    if (args.resourceUpdateNotify && isRunning()) {
        transport.sendNotification<Json::ResourceListChangedNotification>(Json::NotificationParams{});
    }
}

void Server::addResTemplate(ServerType::ResTemplate& resTemplate)
{
    resTemplates.emplace_back(&resTemplate);
    if (args.resourceUpdateNotify && isRunning()) {
        transport.sendNotification<Json::ResourceListChangedNotification>(Json::NotificationParams{});
    }
}
