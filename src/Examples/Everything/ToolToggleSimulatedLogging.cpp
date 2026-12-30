#include "ToolToggleSimulatedLogging.h"
#include "ServerIcons.h"
#include "Utility.h"

#include "NisseMCP/Schema.h"

namespace MCP = ThorsAnvil::Nisse::MCP;
using namespace std::string_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/toggle-simulated-logging.ts
ToolToggleSimulatedLogging::ToolToggleSimulatedLogging()
{
    name = "toggle-simulated-logging";
    title = "Toggle Simulated Logging";
    description = "Toggles simulated, random-leveled logging on or off. Deprecated: 2025-era clients only, since "
                  "protocol version 2026-07-28 removes logging/setLevel; use trigger-log-messages with a per-request "
                  "log level instead.";
    icons = toolIcons;
    annotations =
    {
        .readOnlyHint = false,
        .destructiveHint = false,
        .idempotentHint = false,
        .openWorldHint = false,
    };
    inputSchema = MCP::Schema{};
}

void ToolToggleSimulatedLogging::call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& /*values*/, MCP::Data::InputResponses const& /*input*/)
{
    // TODO: First call:  Start a timer that sends a "notifications/message" with a random level every 5 seconds
    //                    (skipping any below the level the client set with "logging/setLevel").
    //       Second call: Stop the timer.
    sendNotSupported(toolTransport, "simulated logging", "2025-era protocol (logging/setLevel) and Reactor::addTimer()");
}
