#include "EverythingServer.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

using namespace std::string_literals;

EverythingServer::EverythingServer(MCP::Transport& transport)
    : Server{   MCP::ServerConfigBuilder{}
                    .name("Everything")
                    .version("1.0.0")
                    .title("Everything Reference Server C++")
                    .instructions("Test Server proving functionality to test MCP protocol")
                    .addSupportedVersion(MCP::Version::v2026_07_28)
                    .disablePromptUpdateNotify()
                    .disableResourceUpdateNotify()
                    .disableToolUpdateNotify()
                    .setTTL(std::chrono::hours{1})
                    .build(),
                transport
            }
    , collectionItems
        {
            { .id= 1, .name= "Summer Hat"s,     .price= 29.99, .category= "accessories"s },
            { .id= 2, .name= "Beach Towel"s,    .price= 19.99, .category= "accessories"s },
            { .id= 3, .name= "Sunglasses"s,     .price= 49.99, .category= "accessories"s },
            { .id= 4, .name= "Flip Flops"s,     .price= 14.99, .category= "footwear"s },
            { .id= 5, .name= "Sunscreen SPF50"s,.price= 12.99, .category= "skincare"s },
        }
    , localData("docs", "demo://resource/static/document")
    , summerSpecials{collectionItems}
    , collectionText{"demo://resource/dynamic/text/{resourceId}"}
    , collectionBlob{"demo://resource/dynamic/blob/{resourceId}"}
    , collectionByCategory{collectionItems}
    , collectionItem{collectionItems}
    , resourceMinted{mintedData}
    , toolGzipFileAsResource{mintedData}
{
    addPrompt(promptSimple);
    addPrompt(promptArgs);
    addPrompt(promptCompletion);
    addPrompt(promptResource);

    localData.addResource(*this);
    addResource(summerSpecials);
    addResource(collectionText);
    addResource(collectionBlob);
    addResource(collectionByCategory);
    addResource(collectionItem);
    addResource(resourceMinted);

    addTool(toolEcho);
    addTool(toolGetAnnotatedMessage);
    addTool(toolGetResourceLinks);
    addTool(toolGetResourceReference);
    addTool(toolGetRootsList);
    addTool(toolGetStructuredContent);
    addTool(toolGetSum);
    addTool(toolGetTinyImage);
    addTool(toolGzipFileAsResource);
    addTool(toolPrintEnviroment);
    addTool(toolGetHeaderPrams);
    addTool(toolTriggerElicitationRequest);
    addTool(toolTriggerSamplingRequest);
    addTool(toolSimulateResearchQuery);
    addTool(toolTriggerElicitAsync);
    addTool(toolTriggerLongRunning);
    addTool(toolTriggerMultiStepElicit);
    addTool(toolTriggerSamplingAsync);
    addTool(toolTriggerUrlElicitation);

    // Written but not added, because NisseMCP does not support all needed features yet.
    //      ToolTriggerEvent, ToolTriggerListChanged, ToolTriggerLogMessages, ToolTriggerResourceUpdate
    // These two are only for 2025-era clients.
    //      ToolToggleSimulatedLogging, ToolToggleSubscriberUpdates
}
