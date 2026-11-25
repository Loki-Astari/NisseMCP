#include "ToolEcho.h"

#include "NisseMCP/DataTool.h"
#include "NisseMCP/PODValue.h"
#include "ServerIcons.h"
#include "Utility.h"
#include "NisseMCP/DataContent.h"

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
        .type = MCP::Data::PODType::Object,
    };
    inputSchema.properties["message"] = {.type = MCP::Data::PODType::String};
}

void ToolEcho::call(MCP::ServerToolTransport& toolTransport, MCP::Data::PODValueMap const& values)
{
    std::string message = std::get<std::string>(getOrDefaultByRef(values, "message", MCP::Data::PODValue{""}).getValue());

    toolTransport.sendContent(MCP::Data::TextContent{.text = std::format("Echo: {}", message)});
}
