#include "ToolGetHeaderParams.h"
#include "ServerIcons.h"
#include "NisseMCP/DataTool.h"
#include "NisseMCP/DataCommon.h"
#include "ThorSerialize/JsonThor.h"
#include "Utility.h"

using namespace std::string_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/get-header-params.ts
ToolGetHeaderParam::ToolGetHeaderParam()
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
    inputSchema =
    {
        .schema = "https://json-schema.org/draft/2020-12/schema",
        .type = MCP::Data::PODType::Object,
        .required = {{"region"}},
        .additionalProperties = false,
    };
    inputSchema.properties["region"] =
    {
        .type = MCP::Data::PODType::String,
        .description = "A region name, e.g. eu-west. Mirrored into the Mcp-Param-Region HTTP header.",
        .xMCPHeader = "Region"
    };
    inputSchema.properties["repeat"] =
    {
        .type = MCP::Data::PODType::Integer,
        .description = "How many times to repeat the region in the result (1-3)",
        .defaultValue = 1L,
        .minimum = 1,
        .maximum = 3,
    };
    outputSchema =
    {
        .schema = "https://json-schema.org/draft/2020-12/schema",
        .type = MCP::Data::PODType::Object,
        .required = {{"region", "regionHeader", "repeated"}},
        .additionalProperties = false,
    };
    outputSchema->properties["region"] =
    {
        .type = MCP::Data::PODType::String,
    };
    outputSchema->properties["regionHeader"] =
    {
        .description = "The Mcp-Param-Region header the request carried, if any",
        .anyOf = {{{ .type = MCP::Data::PODType::String}, { .type = MCP::Data::PODType::Null }}},
    };
    outputSchema->properties["repeated"] =
    {
        .type   = MCP::Data::PODType::Array,
        .items   = {{.type = MCP::Data::PODType::String}},
    };
}

using StringNull = std::unique_ptr<std::string>;

struct LocalStructuredData
{
    std::string     region;
    StringNull      regionHeader;   // mcp-param-region
    MCP::Strings    repeated;
};
ThorsAnvil_MakeTrait(LocalStructuredData, region, regionHeader, repeated);
void ToolGetHeaderParam::call(MCP::ServerToolTransport& toolTransport, MCP::Data::PODValueMap const& values)
{
    std::string region      = std::get<std::string>(getOrDefaultByRef(values, "region", MCP::Data::PODValue{""}).getValue());
    std::string repeatStr   = std::get<std::string>(getOrDefaultByRef(values, "repeat", MCP::Data::PODValue{""}).getValue());
    std::string headerStr   = std::get<std::string>(getOrDefaultByRef(values, "mcp-param-region", MCP::Data::PODValue{""}).getValue());

    long            repeat  = repeatStr == "" ? 1 : std::stol(repeatStr);
    StringNull      header  = headerStr == "" ? nullptr : std::make_unique<std::string>(headerStr);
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

    LocalStructuredData x{region, std::move(header), repeated};

    toolTransport.sendStructuredData(LocalStructuredData{region, std::move(header), repeated});
}
