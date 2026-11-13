#include "Server.h"
#include "JsonPrompt.h"
#include "Transport.h"
#include "JsonDiscovery.h"

using namespace ThorsAnvil::Nisse::MCP;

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
                .prompts = buildCapabilityPrompt(),
                .tools = {},
                .resources = {}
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
            // Error;
            // TODO transport.sendError
        }
        ServerType::Prompt& prompt = *(*find);
        transport.sendResponse(Json::GetPromptResult{{}, Json::ResultType::complete, prompt.description, prompt.execute(param.arguments.value())});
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

std::optional<Json::Capability> Server::buildCapabilityPrompt() const
{
    return prompts.empty()
        ? std::optional<Json::Capability>{}
        : Json::Capability{.listChanged = args.promptUpdateNotify};
}
