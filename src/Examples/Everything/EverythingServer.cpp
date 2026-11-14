#include "EverythingServer.h"

EverythingServer::EverythingServer(ThorsAnvil::Nisse::MCP::Transport& transport)
    : Server{   ThorsAnvil::Nisse::MCP::ServerArgs{"Everything", "1.0.0", "Test Server proving functionality to test MCP protocol"}
                    .addSupportedVersion(ThorsAnvil::Nisse::MCP::Version::v2026_07_28)
                    .setTTL(std::chrono::hours{1}),
                transport
            }
{}
