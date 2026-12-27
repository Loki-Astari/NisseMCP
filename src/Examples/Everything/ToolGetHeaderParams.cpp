#include "ToolGetHeaderParams.h"
#include "ServerIcons.h"
#include "Utility.h"

#include "NisseMCP/Schema.h"

#include <string>
#include <memory>
#include <variant>
#include <map>
#include <algorithm>

using namespace std::string_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/get-header-params.ts
ToolGetHeaderParams::ToolGetHeaderParams()
{
    name = "get-header-params";
    title = "Get Header Params Tool";
    description =
        "Returns its region argument and the Mcp-Param-Region HTTP header it arrived in. Demonstrates "
        "x-mcp-header (a 2026-07-28 Streamable HTTP client mirrors the argument into the header) and "
        "JSON Schema 2020-12 input and output schemas.";
    icons = toolIcons;
    annotations =
    {
        .readOnlyHint       = true,
        .destructiveHint    = false,
        .idempotentHint     = true,
        .openWorldHint      = false,
    };
    inputSchema = MCP::Schema{}
                    .allowAdditionalProperties(false)
                    .addProperty(MCP::Zod{"region", MCP::Data::PODType::String}
                                    .description("A region name, e.g. eu-west. Mirrored into the Mcp-Param-Region HTTP header.")
                                    .xMCPHeader("Region")
                                    .isRequired())
                    .addProperty(MCP::Zod{"repeat", MCP::Data::PODType::Integer}
                                    .description("How many times to repeat the region in the result (1-3)")
                                    .defaultValue(1L)
                                    .minimum(1)
                                    .maximum(3));
    outputSchema = MCP::Schema{}
                    .setOutputType(MCP::Data::PODType::Object)
                    .allowAdditionalProperties(false)
                    .addProperty(MCP::Zod{"region", MCP::Data::PODType::String}
                                    .isRequired())
                    .addProperty(MCP::Zod{"regionHeader"}
                                    .description("he Mcp-Param-Region header the request carried, if any")
                                    .anyOf({MCP::Data::PODType::String, MCP::Data::PODType::Null})
                                    .isRequired())
                    .addProperty(MCP::Zod{"repeated", MCP::Data::PODType::Array}
                                    .items(MCP::Data::PODType::String)
                                    .isRequired());
}

using StringNull = std::unique_ptr<std::string>;

struct LocalStructuredData
{
    std::string     region;
    StringNull      regionHeader;   // mcp-param-region
    MCP::Strings    repeated;
};
ThorsAnvil_MakeTrait(LocalStructuredData, region, regionHeader, repeated);
void ToolGetHeaderParams::call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& /*input*/)
{
    std::string region      = values["region"];                         // std::get<std::string>(getOrDefaultByRef(values, "region", MCP::Data::PODValue{""}).getValue());
    long        repeat      = values["repeat"];                         // std::get<std::string>(getOrDefaultByRef(values, "repeat", MCP::Data::PODValue{""}).getValue());
    // TODO get headers into "values"
    // TODO get environment into values.
    StringNull  header      = values["mcp-param-region"].ptr_or_null<std::string>();  //std::get<std::string>(getOrDefaultByRef(values, "mcp-param-region", MCP::Data::PODValue{""}).getValue());

    MCP::Strings    repeated;

    if (region != "") {
        repeated.emplace_back(region);
    }
    if (header) {
        repeated.emplace_back(*header);
    }

    std::map<std::string, long>     count;
    auto last = std::remove_if(std::begin(repeated), std::end(repeated), [&count, &repeat](std::string const& v){return ++count[v] > repeat;});
    repeated.erase(last, std::end(repeated));

    toolTransport.sendStructuredData(LocalStructuredData{region, std::move(header), repeated});
}
