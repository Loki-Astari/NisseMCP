#include "ToolGetResourceReference.h"
#include "Resource.h"
#include "NisseMCP/NisseMCPConfig.h"
#include "NisseMCP/PODValue.h"
#include "ServerIcons.h"
#include "Utility.h"

#include "NisseMCP/Schema.h"

#include <initializer_list>   // nvim-auto-include
#include <string>
#include <variant>

namespace MCP = ThorsAnvil::Nisse::MCP;
using namespace std::string_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/get-resource-reference.ts
ToolGetResourceReference::ToolGetResourceReference()
{
    name = "get-resource-reference";
    title = "Get Resource Reference Tool";
    description = "Returns a resource reference that can be used by MCP clients";
    icons = toolIcons;
    annotations =
    {
        .readOnlyHint = true,
        .destructiveHint = false,
        .idempotentHint = true,
        .openWorldHint = false,
    };
    inputSchema = MCP::Schema{}
                    .addProperty(MCP::Zod{"resourceType", MCP::Data::PODType::String}
                                    .enumValue({"Text", "Blob"})
                                    .defaultValue("Text")
                                    .description("Whether to reference a text resource or a blob resource")
                                )
                    .addProperty(MCP::Zod{"resourceId", MCP::Data::PODType::Integer}
                                    .defaultValue(1L)
                                    .description("ID of the text or blob resource to fetch, a positive integer")
                                );
}

void ToolGetResourceReference::call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& /*input*/)
{
    const std::string resourceType = values["resourceType"];

    /* v8 ignore next -- unreachable: the input schema's enum rejects any other resourceType before the handler runs */
    if (resourceType != "Text" && resourceType != "Blob") {
        throw std::runtime_error(std::format("Invalid resourceType: {}. Must be 'Text' or 'Blob'.", resourceType));
    }

    // Validate resourceId argument
    long resourceId;
    bool ok = false;
    try
    {
        resourceId = values["resourceId"];
        ok = true;
    }
    catch (std::bad_variant_access const& e) {}
    if (!ok || resourceId < 1) {
        std::stringstream  value;
        value << values["resourceId"];
        throw std::runtime_error{std::format("Invalid resourceId: {}. Must be a finite positive integer.", value.str())};
    }

    // Get resource based on the resource type
    const URL uri = resourceType == "Text"
                        ? textResourceUri(resourceId)
                        : blobResourceUri(resourceId);
    const MCP::Data::TextBlobResourceContent resource = resourceType == "Text"
                        ? textResource(uri, resourceId)
                        : blobResource(uri, resourceId);

    toolTransport.sendResponse(std::initializer_list<MCP::Data::ContentBlock>
    {
        MCP::Data::TextContent{.text = std::format("Returning resource reference for Resource {}:", resourceId)},
        MCP::Data::EmbeddedResource{.resource = resource},
        MCP::Data::TextContent{.text = std::format("You can access this resource using the URI: {}", resource.uri)}
    });
}
