#include "ToolTriggerEvent.h"
#include "ServerIcons.h"
#include "Utility.h"

#include "NisseMCP/Schema.h"

#include <format>
#include <string>

namespace MCP = ThorsAnvil::Nisse::MCP;
using namespace std::string_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/trigger-event.ts
ToolTriggerEvent::ToolTriggerEvent()
{
    name = "trigger-event";
    title = "Trigger Event Tool";
    description = "Raises the Events extension's custom-event on every open events/stream and webhook subscribed to it. "
                  "With kind error it sends a recoverable notifications/events/error instead, and with kind "
                  "terminate it ends those subscriptions with notifications/events/terminated.";
    icons = toolIcons;
    annotations =
    {
        .readOnlyHint = false,
        .destructiveHint = false,
        .idempotentHint = false,
        .openWorldHint = false,
    };
    inputSchema = MCP::Schema{}
                    .addProperty(MCP::Zod{"kind", MCP::Data::PODType::String}
                                    .enumValue({"event", "error", "terminate"})
                                    .defaultValue("event")
                                    .description("event: deliver a custom-event occurrence; error: send notifications/events/error and keep the "
                                                 "streams open; terminate: send notifications/events/terminated and close the streams, and end "
                                                 "webhook subscriptions with a terminated envelope"))
                    .addProperty(MCP::Zod{"message", MCP::Data::PODType::String}
                                    .maxLength(500)
                                    .defaultValue("Hello from trigger-event")
                                    .description("The event's message, or the reason given for an error or termination"))
                    .addProperty(MCP::Zod{"severity", MCP::Data::PODType::String}
                                    .enumValue({"info", "warning", "error"})
                                    .defaultValue("info")
                                    .description("The event's severity, matched against each stream's minSeverity (kind event only)"));
}

void ToolTriggerEvent::call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& /*input*/)
{
    std::string const&  kind = values["kind"].getData<std::string>();
    std::string const   what = (kind == "event") ? std::format("custom-event ({})", values["severity"])
                             : (kind == "error") ? "notifications/events/error"s
                             :                     "notifications/events/terminated"s;

    // TODO: Send it to every open "events/stream" (and webhook), then report how many there were.
    sendNotSupported(toolTransport, what, "Events extension (io.modelcontextprotocol/events)");
}
