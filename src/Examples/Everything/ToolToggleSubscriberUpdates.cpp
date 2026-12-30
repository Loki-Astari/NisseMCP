#include "ToolToggleSubscriberUpdates.h"
#include "ServerIcons.h"
#include "Utility.h"

#include "NisseMCP/Schema.h"

namespace MCP = ThorsAnvil::Nisse::MCP;
using namespace std::string_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/toggle-subscriber-updates.ts
ToolToggleSubscriberUpdates::ToolToggleSubscriberUpdates()
{
    name = "toggle-subscriber-updates";
    title = "Toggle Subscriber Updates";
    description = "Toggles simulated resource subscription updates on or off. Deprecated: 2025-era clients only, "
                  "since protocol version 2026-07-28 removes resources/subscribe; use trigger-resource-update with a "
                  "subscriptions/listen stream instead.";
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

void ToolToggleSubscriberUpdates::call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& /*values*/, MCP::Data::InputResponses const& /*input*/)
{
    // TODO: First call:  Start a timer that sends "notifications/resources/updated" every 5 seconds
    //                    for each resource the client subscribed to with "resources/subscribe".
    //       Second call: Stop the timer.
    sendNotSupported(toolTransport, "simulated resource updates", "2025-era protocol (resources/subscribe) and Reactor::addTimer()");
}
