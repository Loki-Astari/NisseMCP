#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_TOGGLE_SIMULATED_LOGGING_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_TOGGLE_SIMULATED_LOGGING_H

#include "NisseMCP/ServerTypeTool.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/toggle-simulated-logging.ts
class ToolToggleSimulatedLogging: public MCP::ServerType::Tool
{
    public:
        ToolToggleSimulatedLogging();
        virtual void call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& input) override;
};

#endif
