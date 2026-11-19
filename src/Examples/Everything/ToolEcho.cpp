#include "ToolEcho.h"

#include "NisseMCP/JsonTool.h"
#include "ServerIcons.h"
#include "Utility.h"
#include "NisseMCP/JsonContent.h"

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
    inputSchema =
    {
        .schema = "https://json-schema.org/draft/2020-12/schema",
        .type = MCP::Json::Object,
    };
    inputSchema.properties["message"] = {.type = MCP::Json::String};
}

void ToolEcho::call(MCP::ServerToolTransport& toolTransport, MCP::Json::MapJSONObject const& arguments) const
{
    std::string message = getOrDefaultByRef(arguments, "message", MCP::Json::JSONObject{}).getString();

    toolTransport.sendContent(MCP::Json::TextContent{.text = std::format("Echo: {}", message)});
}
