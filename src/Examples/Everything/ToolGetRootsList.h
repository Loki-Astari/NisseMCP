#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_GET_ROOTS_LIST_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_GET_ROOTS_LIST_H

#include "NisseMCP/ServerTypeTool.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/get-roots-list.ts
class ToolGetRootsList: public MCP::ServerType::Tool
{
    bool handleRootList(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::ListRootResultRoots const& roots);
    public:
        ToolGetRootsList();
        virtual void call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& input) override;
};

#endif
