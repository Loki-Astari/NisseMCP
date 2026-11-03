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

    addAction<Json::RequestDiscovery>([&](Json::RequestDiscovery&& /*param*/, ActionTransport const& /*transport*/) -> Json::ResponseDiscovery
    {
        static Json::ResponseDiscovery    result
        {
            .resultType         = Json::ResultType::complete,
            .supportedVersions  = args.supported,
            .capabilities       = {
                .prompts = buildCapabilityPrompt(),
                .tools = {},
                .resources = {}
            },
            ._meta              = Json::ResponseMeta{
                .serverInfo = Json::Implementation{
                    .name = args.name,
                    .version = args.version
                }
            },
            .instructions       = args.instructions,
            .ttlMs              = args.ttlMs,
            .cacheScope         = Json::CacheScope::Public
        };
        return result;
    });

    addAction<Json::RequestPromptList>([&](Json::RequestPromptList&& param, ActionTransport const& /*transport*/) -> Json::ResponsePromptList
    {
        std::size_t cursor = 0;
        if (param.cursor.has_value()) {
            cursor = std::stoul(param.cursor.value());
        }
        std::vector<std::reference_wrapper<Json::Prompt>>   localPrompt;
        static const std::size_t localPromptBlockSize = 5;

        const std::size_t start = cursor * localPromptBlockSize;
        const std::size_t end   = std::min(start + localPromptBlockSize, prompts.size());
        for (std::size_t loop = start; loop < end; ++loop) {
            localPrompt.emplace_back(*prompts[loop]);
        }
        return Json::ResponsePromptList{{}, Json::ResultType::complete, localPrompt, localPrompt.size() == 0 ? "" : std::to_string(cursor + 1), 600000, Json::CacheScope::Public};
    });

    addAction<Json::RequestPrompt>([&](Json::RequestPrompt&& param, ActionTransport const& /*transport*/) -> Json::ResponsePrompt
    {
        auto find = std::find_if(std::begin(prompts), std::end(prompts), [&](Prompt const* prompt){return prompt->name == param.name;});
        if (find == std::end(prompts)) {
            // Error;
            // TODO
            return Json::ResponsePrompt{};
        }
        Prompt& prompt = *(*find);
        return Json::ResponsePrompt{{}, Json::ResultType::complete, prompt.description, prompt.execute(param.arguments.value())};
    });

}

void Server::addPrompt(Prompt& prompt)
{
    prompts.emplace_back(&prompt);
    if (args.promptUpdateNotify && isRunning()) {
        transport.sendNotification<Json::NotificationListChanged>(Json::NotificationListChanged{});
    }
}

std::optional<Json::Capability> Server::buildCapabilityPrompt() const
{
    return prompts.empty()
        ? std::optional<Json::Capability>{}
        : Json::Capability{.listChanged = args.promptUpdateNotify};
}
