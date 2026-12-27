#include "ToolGetResourceLinks.h"
#include "Resource.h"
#include "NisseMCP/NisseMCPConfig.h"
#include "NisseMCP/PODValue.h"
#include "ServerIcons.h"
#include "Utility.h"

#include "NisseMCP/Schema.h"

#include <string>
#include <variant>

namespace MCP = ThorsAnvil::Nisse::MCP;
using namespace std::string_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/get-resource-links.ts
ToolGetResourceLinks::ToolGetResourceLinks()
{
    name = "get-resource-links";
    title = "Get Resource Links Tool";
    description = "Returns up to ten resource links that reference different types of resources";
    icons = toolIcons;
    annotations =
    {
        .readOnlyHint = true,
        .destructiveHint = false,
        .idempotentHint = true,
        .openWorldHint = false,
    };
    inputSchema = MCP::Schema{}
                    .addProperty(MCP::Zod{"count", MCP::Data::PODType::Integer}
                                    .description("Number of resource links to return (1-10)")
                                    .minimum(1)
                                    .maximum(10)
                                    .defaultValue(3L)
                                );
}

void ToolGetResourceLinks::call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& /*input*/)
{
    long count = values["count"];
    std::vector<MCP::Data::ContentBlock> reply;
    reply.emplace_back(MCP::Data::TextContent{.text = std::format("Here are {} resource links to resources available in this server:", count)});
    for (long resourceId = 1; resourceId <= count; ++resourceId)
    {
        // Even resourceIds are text resources, odd ones are blob resources
        const bool isText = resourceId % 2 == 0;
        const URL uri = isText
                        ? textResourceUri(resourceId)
                        : blobResourceUri(resourceId);

        // Get resource based on the resource type
        const MCP::Data::TextBlobResourceContent resource = isText
                        ? textResource(uri, resourceId)
                        : blobResource(uri, resourceId);

        reply.emplace_back(MCP::Data::ResourceLink
        {
            .name           = std::format("{} Resource {}", (isText ? "Text" : "Blob"), resourceId),
            .uri            = resource.uri,
            .description    = std::format("Resource {}: {}", resourceId, resource.mimeType == "text/plain" ? "plaintext resource" : "binary blob resource"),
            .mimeType       = resource.mimeType,
        });
    }
    toolTransport.sendResponse(reply);
}
