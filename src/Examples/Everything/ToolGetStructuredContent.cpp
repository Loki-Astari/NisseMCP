#include "ToolGetStructuredContent.h"
#include "Resource.h"
#include "NisseMCP/NisseMCPConfig.h"
#include "NisseMCP/PODValue.h"
#include "ServerIcons.h"
#include "Utility.h"

#include "NisseMCP/Schema.h"
#include "ThorSerialize/JsonThor.h"   // nvim-auto-include
#include "ThorSerialize/Traits.h"   // nvim-auto-include

#include <string>
#include <variant>

namespace MCP = ThorsAnvil::Nisse::MCP;
using namespace std::string_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/get-structured-content.ts
ToolGetStructuredContent::ToolGetStructuredContent()
{
    name = "get-structured-content";
    title = "Get Structured Content Tool";
    description = "Returns structured content along with an output schema for client data validation";
    icons = toolIcons;
    annotations =
    {
        .readOnlyHint = true,
        .destructiveHint = false,
        .idempotentHint = true,
        .openWorldHint = false,
    };
    inputSchema = MCP::Schema{}
                    .addProperty(MCP::Zod{"location", MCP::Data::PODType::String}
                                    .description("Choose city")
                                    .enumValue({"New York", "Chicago", "Los Angeles"})
                                );
    outputSchema = MCP::Schema{}
                    .addProperty(MCP::Zod{"temperature", MCP::Data::PODType::Number}.description("Temperature in celsius"))
                    .addProperty(MCP::Zod{"conditions",  MCP::Data::PODType::String}.description("Weather conditions description"))
                    .addProperty(MCP::Zod{"humidity",    MCP::Data::PODType::Number}.description("Humidity percentage"));
}

struct Weather
{
    double          temperature;
    std::string     conditions;
    long            humidity;
};
ThorsAnvil_MakeTrait(Weather, temperature, conditions, humidity);

void ToolGetStructuredContent::call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& /*input*/)
{
    Weather     weather;
    std::string location = values["location"];

    if (location == "New York") {
        weather = Weather
        {
            .temperature    = 33,
            .conditions     = "Cloudy",
            .humidity       = 82,
        };
    }
    if (location == "Chicago") {
        weather = Weather
        {
            .temperature    = 36,
            .conditions     = "Light rain / drizzle",
            .humidity       = 82,
        };
    }
    if (location == "Los Angeles") {
        weather = Weather
        {
            .temperature    = 73,
            .conditions     = "Sunny / Clear",
            .humidity       = 48,
        };
    }
    toolTransport.sendStructuredData(weather);
}
