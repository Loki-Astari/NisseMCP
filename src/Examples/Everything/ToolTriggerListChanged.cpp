#include "ToolTriggerListChanged.h"
#include "ServerIcons.h"
#include "Utility.h"

#include "NisseMCP/Schema.h"

#include <format>

namespace MCP = ThorsAnvil::Nisse::MCP;
using namespace std::string_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/trigger-list-changed.ts
ToolTriggerListChanged::ToolTriggerListChanged()
{
    name = "trigger-list-changed";
    title = "Trigger List Changed Tool";
    description = "Sends a notifications/<list>/list_changed for the tool, prompt or resource list. On protocol version "
                  "2026-07-28 it is delivered on each subscriptions/listen stream that asked for that list; a 2025-era "
                  "client receives it unsolicited.";
    icons = toolIcons;
    annotations =
    {
        .readOnlyHint = true,
        .destructiveHint = false,
        .idempotentHint = false,
        .openWorldHint = false,
    };
    inputSchema = MCP::Schema{}
                    .addProperty(MCP::Zod{"list", MCP::Data::PODType::String}
                                    .enumValue({"tools", "prompts", "resources"})
                                    .description("Which list to announce as changed")
                                    .isRequired());
}

void ToolTriggerListChanged::call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& /*input*/)
{
    // TODO: Send the notification to each "subscriptions/listen" stream that asked for this list.
    //       With 2026-07-28 it must not be sent to a client that did not ask, and we can't tell who asked.
    sendNotSupported(toolTransport, std::format("notifications/{}/list_changed", values["list"]), "subscriptions/listen");
}
