#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_SERVER_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_SERVER_H

#include "ResourceFile.h"
#include "PromptArgs.h"
#include "PromptCompletion.h"
#include "PromptResource.h"
#include "PromptSimple.h"
#include "ResourceGroupDir.h"
#include "ResourceCollection.h"
#include "ResourceMinted.h"

#include "NisseMCP/Server.h"

// Copy of the Everything server:
//    https://github.com/modelcontextprotocol/servers/tree/main/src/everything

class EverythingServer: public ThorsAnvil::Nisse::MCP::Server
{
    PromptArgs          promptArgs;
    PromptCompletion    promptCompletion;
    PromptResource      promptResource;
    PromptSimple        promptSimple;

    ResourceGroupDir    localData;
    ResourceFile        resourceFile4;
    ResourceCollectionCollectionItem    summerSpecials;
    CollectionByCategory                collectionByCategory;
    CollectionItemById                  collectionItem;
    ResourceMinted      resourceMinted;

    public:
        EverythingServer(ThorsAnvil::Nisse::MCP::Transport& transport);
};

#endif
