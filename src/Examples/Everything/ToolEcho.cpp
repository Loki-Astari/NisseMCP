#include "ToolEcho.h"
#include "NisseMCP/NisseMCPConfig.h"
#include "NisseMCP/PODValue.h"
#include "ServerIcons.h"
#include "Utility.h"

#include "NisseMCP/Schema.h"

#include <string>
#include <variant>

namespace MCP = ThorsAnvil::Nisse::MCP;
using namespace std::string_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/echo.ts
ToolEcho::ToolEcho()
{
    name = "echo";
    title = "Echo Tool";
    description = "Echoes back the input string";
    icons = toolIcons;
    annotations =
    {
        .readOnlyHint = true,
        .destructiveHint = false,
        .idempotentHint = true,
        .openWorldHint = false,
    };
    inputSchema = MCP::Schema{}
                    .addProperty(MCP::Zod{"message", MCP::Data::PODType::String});
}

void ToolEcho::call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values)
{
    toolTransport.sendResponse(std::initializer_list<MCP::Data::ContentBlock>{MCP::Data::TextContent{.text = std::format("Echo: {}", values["message"])}});
}
