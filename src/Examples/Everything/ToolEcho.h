#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOLS_ECHO_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOLS_ECHO_H

#include "NisseMCP/Server.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/echo.ts
class ToolEcho: public MCP::ServerType::Tool
{
    public:
        ToolEcho();
        virtual void call(MCP::ServerToolTransport& toolTransport, MCP::Data::MapJSONObject const& arguments) const override;
};

#endif
