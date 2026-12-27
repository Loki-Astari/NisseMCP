#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_GET_RESOURCE_LINKS_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_GET_RESOURCE_LINKS_H

#include "NisseMCP/ServerTypeTool.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/get-resource-links.ts
class ToolGetResourceLinks: public MCP::ServerType::Tool
{
    public:
        ToolGetResourceLinks();
        virtual void call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& input) override;
};

#endif
