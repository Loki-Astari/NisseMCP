#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_GET_RESOURCE_REFERENCE_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_GET_RESOURCE_REFERENCE_H

#include "NisseMCP/ServerTypeTool.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/get-resource-reference.ts
class ToolGetResourceReference: public MCP::ServerType::Tool
{
    public:
        ToolGetResourceReference();
        virtual void call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& input) override;
};

#endif
