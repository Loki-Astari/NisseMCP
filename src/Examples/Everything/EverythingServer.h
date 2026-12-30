#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_SERVER_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_SERVER_H

#include "PromptArgs.h"
#include "PromptCompletion.h"
#include "PromptResource.h"
#include "PromptSimple.h"
#include "ResourceGroupDir.h"
#include "ResourceCollection.h"
#include "ResourceResource.h"
#include "ResourceMinted.h"
#include "ToolEcho.h"
#include "ToolGetAnnotatedMessage.h"
#include "ToolGetResourceLinks.h"
#include "ToolGetResourceReference.h"
#include "ToolGetRootsList.h"
#include "ToolGetStructuredContent.h"
#include "ToolGetSum.h"
#include "ToolGetTinyImage.h"
#include "ToolGzipFileAsResource.h"
#include "ToolPrintEnvironment.h"
#include "ToolGetHeaderParams.h"
#include "ToolTriggerElicitRequest.h"
#include "ToolTriggerSamplingRequest.h"
#include "ToolSimulateResearchQuery.h"
#include "ToolTriggerElicitAsync.h"
#include "ToolTriggerLongRunning.h"
#include "ToolTriggerMultiStepElicit.h"
#include "ToolTriggerSamplingAsync.h"
#include "ToolTriggerUrlElicitation.h"

#include "NisseMCP/Server.h"

// Copy of the Everything server:
//    https://github.com/modelcontextprotocol/servers/tree/main/src/everything

class EverythingServer: public ThorsAnvil::Nisse::MCP::Server
{
    // Data
    CollectionItems const               collectionItems;
    MintedData                          mintedData;

    // Prompts
    PromptArgs                          promptArgs;
    PromptCompletion                    promptCompletion;
    PromptResource                      promptResource;
    PromptSimple                        promptSimple;

    // Resources
    ResourceGroupDir                    localData;
    // Resource that filter "collectionItems
    ResourceCollectionCollectionItem    summerSpecials;
    ResourceText                        collectionText;
    ResourceBlob                        collectionBlob;
    CollectionByCategory                collectionByCategory;
    CollectionItemById                  collectionItem;
    // Minted Resource
    ResourceMinted                      resourceMinted;


    // Tools
    ToolEcho                            toolEcho;
    ToolGetAnnotatedMessage             toolGetAnnotatedMessage;
    ToolGetResourceLinks                toolGetResourceLinks;
    ToolGetResourceReference            toolGetResourceReference;
    ToolGetRootsList                    toolGetRootsList;
    ToolGetStructuredContent            toolGetStructuredContent;
    ToolGetSum                          toolGetSum;
    ToolGetTinyImage                    toolGetTinyImage;
    ToolGzipFileAsResource              toolGzipFileAsResource;
    ToolPrintEnvironment                toolPrintEnviroment;
    ToolGetHeaderParams                 toolGetHeaderPrams;
    ToolTriggerElicitationRequest       toolTriggerElicitationRequest;
    ToolTriggerSamplingRequest          toolTriggerSamplingRequest;
    ToolSimulateResearchQuery           toolSimulateResearchQuery;
    ToolTriggerElicitAsync              toolTriggerElicitAsync;
    ToolTriggerLongRunning              toolTriggerLongRunning;
    ToolTriggerMultiStepElicit          toolTriggerMultiStepElicit;
    ToolTriggerSamplingAsync            toolTriggerSamplingAsync;
    ToolTriggerUrlElicitation           toolTriggerUrlElicitation;

    public:
        EverythingServer(ThorsAnvil::Nisse::MCP::Transport& transport);
};

#endif
