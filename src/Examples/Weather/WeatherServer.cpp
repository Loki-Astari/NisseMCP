#include "WeatherServer.h"
#include "NisseMCP/JsonDiscovery.h"
#include "NisseMCP/Server.h"

WeatherServer::WeatherServer(ThorsAnvil::Nisse::MCP::Transport& transport)
    : Server(transport)
{
    using ThorsAnvil::Nisse::MCP::JsonRequestDiscovery;
    using ThorsAnvil::Nisse::MCP::JsonResponseDiscovery;
    using ThorsAnvil::Nisse::MCP::ActionTransport;

    addAction<JsonRequestDiscovery, JsonResponseDiscovery>("server/discover", [](JsonRequestDiscovery&& /*param*/, ActionTransport const& /*transport*/) -> JsonResponseDiscovery
    {
        return JsonResponseDiscovery{.resultType = "complete", .supportedVersions = {"2026-07-28"}, .capabilities = {.tools = {}, .resources = {}}, ._meta = {.serverInfo = {.name = "Weather", .version = "1.0.0"}}, .instructions = "This server provides weather and resource utilities.", .ttlMs = 3600000, .cacheScope = "public"};
    });
}
