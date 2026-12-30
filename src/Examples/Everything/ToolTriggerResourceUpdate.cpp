#include "ToolTriggerResourceUpdate.h"
#include "ServerIcons.h"
#include "Utility.h"

#include "NisseMCP/Schema.h"

#include <format>

namespace MCP = ThorsAnvil::Nisse::MCP;
using namespace std::string_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/trigger-resource-update.ts
ToolTriggerResourceUpdate::ToolTriggerResourceUpdate()
{
    name = "trigger-resource-update";
    title = "Trigger Resource Update Tool";
    description = "Sends a notifications/resources/updated for a resource URI. On protocol version 2026-07-28 it is "
                  "delivered on each subscriptions/listen stream whose resourceSubscriptions name the URI; a 2025-era "
                  "client receives it once it has called resources/subscribe for the URI.";
    icons = toolIcons;
    annotations =
    {
        .readOnlyHint = true,
        .destructiveHint = false,
        .idempotentHint = false,
        .openWorldHint = false,
    };
    inputSchema = MCP::Schema{}
                    .addProperty(MCP::Zod{"uri", MCP::Data::PODType::String}
                                    .description("The URI of the resource to announce as updated, e.g. demo://resource/dynamic/text/1")
                                    .isRequired());
}

void ToolTriggerResourceUpdate::call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& /*input*/)
{
    // TODO: Send the notification to each "subscriptions/listen" stream with this URI in its resourceSubscriptions.
    sendNotSupported(toolTransport, std::format("notifications/resources/updated for {}", values["uri"]), "subscriptions/listen");
}
