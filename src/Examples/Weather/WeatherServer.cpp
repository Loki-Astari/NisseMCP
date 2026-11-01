#include "WeatherServer.h"
#include <chrono>
#include "NisseMCP/JsonDiscovery.h"
#include "NisseMCP/Server.h"

WeatherServer::WeatherServer(ThorsAnvil::Nisse::MCP::Transport& transport)
    : Server(ThorsAnvil::Nisse::MCP::ServerArgs{"Weather", "1.0.0", "This server provides weather and resource utilities."}
            .addSupportedVersion(ThorsAnvil::Nisse::MCP::Version::v2026_07_28)
            .setTTL(std::chrono::hours{1}),
            transport)
{
}
