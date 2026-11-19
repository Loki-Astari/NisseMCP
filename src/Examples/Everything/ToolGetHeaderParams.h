#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOLS_GET_HEADER_PARAM_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOLS_GET_HEADER_PARAM_H

#include "NisseMCP/Server.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/get-header-params.ts
class ToolGetHeaderParam: public MCP::ServerType::Tool
{
    public:
        ToolGetHeaderParam();
        virtual void call(MCP::ServerToolTransport& toolTransport, MCP::Json::MapJSONObject const& arguments) const override;
};

#endif
