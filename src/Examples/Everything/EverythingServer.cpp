#include "EverythingServer.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

EverythingServer::EverythingServer(MCP::Transport& transport)
    : Server{   MCP::ServerArgs{"Everything", "1.0.0", "Test Server proving functionality to test MCP protocol"}
                    .addSupportedVersion(MCP::Version::v2026_07_28)
                    .disablePromptUpdateNotify()
                    .setTTL(std::chrono::hours{1}),
                transport
            }
    , resourceFile1{"local/data/file1.txt", "data://resource/f1"}
    , resourceFile2{"local/data/file2.txt", "data://resource/f2"}
    , resourceFile3{"local/data/file3.txt", "data://resource/f3"}
    , resourceFile4{"local/data/file3.txt", "data://resource/f4"}
{
    addPrompt(promptArgs);
    addPrompt(promptCompletion);
    addPrompt(promptResource);
    addPrompt(promptSimple);

    addResource(resourceFile1);
    addResource(resourceFile2);
    addResource(resourceFile3);
    addResource(resourceFile4);
}
