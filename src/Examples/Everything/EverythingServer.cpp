#include "EverythingServer.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

EverythingServer::EverythingServer(MCP::Transport& transport)
    : Server{   MCP::ServerConfigBuilder{"Everything", "1.0.0"}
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
            { .id= 1, .name= "Summer Hat",      .price= 29.99, .category= "accessories" },
            { .id= 2, .name= "Beach Towel",     .price= 19.99, .category= "accessories" },
            { .id= 3, .name= "Sunglasses",      .price= 49.99, .category= "accessories" },
            { .id= 4, .name= "Flip Flops",      .price= 14.99, .category= "footwear" },
            { .id= 5, .name= "Sunscreen SPF50", .price= 12.99, .category= "skincare" },
        }
    , localData("local/data", "data://resource")
    , resourceFile4{"local/data/file3.txt", "data://resource/f4"}
    , summerSpecials{collectionItems}
    , collectionByCategory{collectionItems}
    , collectionItem{collectionItems}
    , resourceMinted{mintedData}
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

    addTool(toolEcho);
    addTool(toolGetAnnotatedMessage);
    addTool(toolGetEnv);
    addTool(toolGetHeaderPram);
}
