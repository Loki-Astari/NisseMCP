#include "ToolTriggerLogMessages.h"
#include "ServerIcons.h"
#include "Utility.h"

#include "NisseMCP/Schema.h"

namespace MCP = ThorsAnvil::Nisse::MCP;
using namespace std::string_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/trigger-log-messages.ts
ToolTriggerLogMessages::ToolTriggerLogMessages()
{
    name = "trigger-log-messages";
    title = "Trigger Log Messages Tool";
    description = "Sends one log message at each logging level during the call. On protocol version 2026-07-28 only "
                  "the messages at or above the level the request names in _meta (io.modelcontextprotocol/logLevel) "
                  "are sent, and none if it names no level; a 2025-era client gets those at or above the level it set "
                  "with logging/setLevel. Deprecated: logging is deprecated as of protocol version 2026-07-28.";
    icons = toolIcons;
    annotations =
    {
        .readOnlyHint = true,
        .destructiveHint = false,
        .idempotentHint = true,
        .openWorldHint = false,
    };
    inputSchema = MCP::Schema{};
}

void ToolTriggerLogMessages::call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& /*values*/, MCP::Data::InputResponses const& /*input*/)
{
    // TODO: For each Data::LoggingLevel at or above the request's _meta.logLevel
    //          send "notifications/message" {level, logger: "everything", data: "<level>-level message"}
    //       If the request has no logLevel then nothing must be sent. A tool can't see the request's _meta.
    sendNotSupported(toolTransport, "notifications/message", "request log level and log notifications");
}
