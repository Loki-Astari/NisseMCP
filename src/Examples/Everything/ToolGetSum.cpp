#include "ToolGetSum.h"
#include "NisseMCP/NisseMCPConfig.h"
#include "NisseMCP/PODValue.h"
#include "ServerIcons.h"
#include "Utility.h"

#include "NisseMCP/Schema.h"

#include <string>
#include <variant>

namespace MCP = ThorsAnvil::Nisse::MCP;
using namespace std::string_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/get-sum.ts
ToolGetSum::ToolGetSum()
{
    name = "get-sum";
    title = "Get Sum Tool";
    description = "Returns the sum of two numbers";
    icons = toolIcons;
    annotations =
    {
        .readOnlyHint = true,
        .destructiveHint = false,
        .idempotentHint = true,
        .openWorldHint = false,
    };
    inputSchema = MCP::Schema{}
                    .addProperty(MCP::Zod{"a", MCP::Data::PODType::Number}.description("First number").isRequired())
                    .addProperty(MCP::Zod{"b", MCP::Data::PODType::Number}.description("Second number").isRequired());
}

void ToolGetSum::call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& /*input*/)
{
    const double a   = values["a"];
    const double b   = values["b"];
    const double sum = a + b;
    toolTransport.sendResponse(MCP::Data::TextContent{.text = std::format("The sum of {} and {} is {}.", a, b, sum)});
}
