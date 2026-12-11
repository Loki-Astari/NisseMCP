#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_GZIP_FILE_AS_RESOURCE_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_GZIP_FILE_AS_RESOURCE_H

#include "NisseMCP/ServerTypeTool.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/gzip-file-as-resource.ts
class ToolGzipFileAsResource: public MCP::ServerType::Tool
{
    public:
        ToolGzipFileAsResource();
        virtual void call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values) override;
};

#endif
