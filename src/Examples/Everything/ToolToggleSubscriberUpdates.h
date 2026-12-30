#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_TOGGLE_SUBSCRIBER_UPDATES_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_TOGGLE_SUBSCRIBER_UPDATES_H

#include "NisseMCP/ServerTypeTool.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/toggle-subscriber-updates.ts
class ToolToggleSubscriberUpdates: public MCP::ServerType::Tool
{
    public:
        ToolToggleSubscriberUpdates();
        virtual void call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& input) override;
};

#endif
