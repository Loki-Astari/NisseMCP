#ifndef THORSANVIL_NISSE_MCP_JSON_TOOL_H
#define THORSANVIL_NISSE_MCP_JSON_TOOL_H

#include "NisseMCPConfig.h"
#include "JsonCommon.h"
#include "JsonContent.h"
#include "ThorSerialize/Traits.h"

#include <functional>
#include <string>
#include <type_traits>

namespace ThorsAnvil::Nisse::MCP::Json
{

enum InputType      {String, Boolean, Integer, Number };
enum StringFormat   {None, Uri};
using OptStringFormat = std::optional<StringFormat>;

using Default = ThorsAnvil::Serialize::AnyBlock;
using OptDefault = std::optional<Default>;

struct Property
{
    InputType               type;
    OptString               description;
    OptDefault              defaultValue;       // Type coresponds to "type"                "defaultValue" => "default"
    OptStrings              enumValue;          // Type is "string"                         "enumValue"    => "enum
    OptLong                 minimum;            // Type "number/integer"
    OptLong                 maximum;            // Type "number/integer"
    OptLong                 maxLength;          // Type "string"
    OptStringFormat         format;             // "uri"{Type "string"}
    OptString               xMCPHeader;         // ??                                       "xMCPHeader"   => "x-mcp-header"
};
using Properties = std::map<std::string, Property>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#tool-inputschema
struct InputSchema
{
    OptString               schema;
    std::string             type;
    Properties              properties;

    // TODO [key: string]: unknown;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#tool-outputschema
struct OutputSchema
{
    OptString               schema;
    // TODO [key: string]: unknown;
};
using OptOutputSchema = std::optional<OutputSchema>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#toolannotations
struct ToolAnnotations
{
    OptString               title;
    OptBool                 readOnlyHint;
    OptBool                 destructiveHint;
    OptBool                 idempotentHint;
    OptBool                 openWorldHint;
};
using OptToolAnnotations = std::optional<ToolAnnotations>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#tool
struct Tool
{
    OptIcons                icons;
    std::string             name;
    OptString               title;
    OptString               description;
    InputSchema             inputSchema;
    OptOutputSchema         outputSchema;
    OptToolAnnotations      annotations;
    OptMetaObject           _meta;
};
using Tools = std::vector<Tool>;
using RefTools = std::vector<std::reference_wrapper<Tool>>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#listtoolsresult
struct ListToolsResult
{
    RefTools                tools;
    ResultType              resultType;
    OptString               nextCursor;
    CacheScope              cacheScope;
    long                    ttlMs;
    OptResultMetaObject     _meta;
    // TODO [key: string]: unknown;
};
struct ListToolsResultDecode
{
    Tools                   tools;
    ResultType              resultType;
    OptString               nextCursor;
    CacheScope              cacheScope;
    long                    ttlMs;
    OptResultMetaObject     _meta;
    // TODO [key: string]: unknown;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#calltoolrequestparams
struct CallToolRequestParams
{
    RequestMetaObject       _meta;
    OptInputResponses       inputResponses;
    OptString               requestState;
    std::string             name;
    OptMapJSONObject        arguments;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#calltoolresult
template<typename T>
struct CallToolResult
{
    OptResultMetaObject     _meta;
    ResultType              resultType;
    ContentBlocks           content;
    T                       structuredContent;
    OptBool                 isError;
    // TODO [key: string]: unknown;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#listtoolsrequest
struct ToolList
{
    static std::string const method;
    using Request           = PaginatedRequestParams;
    using Response          = ListToolsResult;
    using ClientResponse    = ListToolsResultDecode;
    using List              = Tool;
};

struct ToolCall
{
    static std::string const method;
    using Request           = CallToolRequestParams;
    // see: https://modelcontextprotocol.io/specification/2026-07-28/schema#calltoolresultresponse
    // Note: The void here will cause anything that tries to use it to fail to compile.
    //       This will be needed when we start defining the Client to get responses from the Tool-Call.
    using Response          = CallToolResult<std::optional<void>>;  // or InputRequiredResult | CallToolResult;
};


}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::Property,                    type, description, defaultValue, enumValue, minimum, maximum, maxLength, format, xMCPHeader);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::InputSchema,                 schema, type, properties);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::OutputSchema,                schema);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ToolAnnotations,             title, readOnlyHint, destructiveHint, idempotentHint, openWorldHint);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::Tool,                        icons, name, title, description, inputSchema, outputSchema, annotations, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ListToolsResult,             tools, resultType, nextCursor, cacheScope, ttlMs, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ListToolsResultDecode,       tools, resultType, nextCursor, cacheScope, ttlMs, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::CallToolRequestParams,       _meta, inputResponses, requestState, name, arguments);
ThorsAnvil_Template_MakeTrait(1, ThorsAnvil::Nisse::MCP::Json::CallToolResult,  _meta, resultType, content, structuredContent, isError);

ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Json::InputSchema, {"schema", "$schema"});
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Json::Property, {"defaultValue", "default"}, {"enumValue", "enum"}, {"xMCPHeader", "x-mcp-header"});

ThorsAnvil_MakeEnumAlt(ThorsAnvil::Nisse::MCP::Json::StringFormat, "none", "uri");
ThorsAnvil_MakeEnumAlt(ThorsAnvil::Nisse::MCP::Json::InputType, "string", "boolean", "integer", "number");

#endif
