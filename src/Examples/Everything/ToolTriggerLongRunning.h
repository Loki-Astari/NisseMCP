#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_TRIGGER_LONG_RUNNING_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_TRIGGER_LONG_RUNNING_H

#include "NisseMCP/ServerTypeTool.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/trigger-long-running-operation.ts
class ToolTriggerLongRunning: public MCP::ServerType::Tool
{
    public:
        ToolTriggerLongRunning();
        virtual void call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& input) override;
};

#endif
