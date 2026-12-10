#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOLS_RESOURCE_LINKS_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOLS_RESOURCE_LINKS_H

#include "NisseMCP/ServerTypeTool.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/get-resource-links.ts
class ToolResourceLinks: public MCP::ServerType::Tool
{
    public:
        ToolResourceLinks();
        virtual void call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values) override;
};

#endif
