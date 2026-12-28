#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_GET_HEADER_PARAMS_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_GET_HEADER_PARAMS_H

#include "NisseMCP/ServerTypeTool.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/get-header-params.ts
class ToolGetHeaderParams: public MCP::ServerType::Tool
{
    public:
        ToolGetHeaderParams();
        virtual void call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& input) override;
};

#endif
