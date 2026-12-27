#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_GET_STRUCTURED_CONTENT
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_GET_STRUCTURED_CONTENT

#include "NisseMCP/ServerTypeTool.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/get-structured-content.ts
class ToolGetStructuredContent: public MCP::ServerType::Tool
{
    public:
        ToolGetStructuredContent();
        virtual void call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& input) override;
};

#endif
