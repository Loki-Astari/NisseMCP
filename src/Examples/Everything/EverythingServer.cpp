#include "EverythingServer.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

EverythingServer::EverythingServer(MCP::Transport& transport)
    : Server{   MCP::ServerArgs{"Everything", "1.0.0", "Test Server proving functionality to test MCP protocol"}
                    .addSupportedVersion(MCP::Version::v2026_07_28)
                    .disablePromptUpdateNotify()
                    .setTTL(std::chrono::hours{1}),
                transport
            }
    , localData("local/data", "data://resource")
    , resourceFile4{"local/data/file3.txt", "data://resource/f4"}
{
    addPrompt(promptArgs);
    addPrompt(promptCompletion);
    addPrompt(promptResource);
    addPrompt(promptSimple);

    localData.addResource(*this);
    addResource(resourceFile4);
    addResource(summerSpecials);
    addResource(collectionByCategory);
    addResource(collectionItem);
    addResource(resourceMinted);
}
