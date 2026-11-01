#include "Server.h"
#include "Transport.h"
#include "JsonDiscovery.h"

using namespace ThorsAnvil::Nisse::MCP;

ServerArgs&& ServerArgs::addSupportedVersion(Version v)
{
    supported.emplace_back(v);
    return std::move(*this);
}
Server::Server(ServerArgs&& inArgs, Transport& transport)
    : Reactor{transport}
    , args{std::move(inArgs)}
{
    if (args.supported.size() == 0) {
        args.supported.emplace_back(Version::v2026_07_28);
    }
    std::sort(std::begin(args.supported), std::end(args.supported));

    using ThorsAnvil::Nisse::MCP::JsonRequestDiscovery;
    using ThorsAnvil::Nisse::MCP::JsonResponseDiscovery;
    using ThorsAnvil::Nisse::MCP::ActionTransport;

    addAction<JsonRequestDiscovery, JsonResponseDiscovery>("server/discover", [&](JsonRequestDiscovery&& /*param*/, ActionTransport const& /*transport*/) -> JsonResponseDiscovery
    {
        static JsonResponseDiscovery    result
        {
            .resultType         = "complete",
            .supportedVersions  = args.supported,
            .capabilities       = {
                .tools = {},
                .resources = {}
            },
            ._meta              = {
                .serverInfo = {
                    .name = args.name,
                    .version = args.version
                }
            },
            .instructions       = args.instructions,
            .ttlMs              = args.ttlMs,
            .cacheScope         = "public"
        };
        return result;
    });

}
