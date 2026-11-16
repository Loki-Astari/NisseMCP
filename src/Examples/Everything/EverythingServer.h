#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_SERVER_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_SERVER_H

#include "NisseMCP/Server.h"
#include "PromptArgs.h"
#include "PromptCompletion.h"
#include "PromptResource.h"
#include "PromptSimple.h"
#include "ResourceFile.h"

// Copy of the Everything server:
//    https://github.com/modelcontextprotocol/servers/tree/main/src/everything

class EverythingServer: public ThorsAnvil::Nisse::MCP::Server
{
    PromptArgs          promptArgs;
    PromptCompletion    promptCompletion;
    PromptResource      promptResource;
    PromptSimple        promptSimple;

    ResourceFile        resourceFile1;
    ResourceFile        resourceFile2;
    ResourceFile        resourceFile3;
    ResourceFile        resourceFile4;
    public:
        EverythingServer(ThorsAnvil::Nisse::MCP::Transport& transport);
};

#endif
