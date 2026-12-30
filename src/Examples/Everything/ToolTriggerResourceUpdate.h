#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_TRIGGER_RESOURCE_UPDATE_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_TRIGGER_RESOURCE_UPDATE_H

#include "NisseMCP/ServerTypeTool.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/trigger-resource-update.ts
class ToolTriggerResourceUpdate: public MCP::ServerType::Tool
{
    public:
        ToolTriggerResourceUpdate();
        virtual void call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& input) override;
};

#endif
