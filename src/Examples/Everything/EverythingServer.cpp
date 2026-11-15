#include "EverythingServer.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

EverythingServer::EverythingServer(MCP::Transport& transport)
    : Server{   MCP::ServerArgs{"Everything", "1.0.0", "Test Server proving functionality to test MCP protocol"}
                    .addSupportedVersion(MCP::Version::v2026_07_28)
                    .disablePromptUpdateNotify()
                    .setTTL(std::chrono::hours{1}),
                transport
            }
{
    addPrompt(promptArgs);
    addPrompt(promptCompletion);
    addPrompt(promptResource);
    addPrompt(promptSimple);
}
