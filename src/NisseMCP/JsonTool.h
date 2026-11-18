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

// https://modelcontextprotocol.io/specification/2026-07-28/schema#tool-inputschema
struct InputSchema
{
    OptString               schema;
    std::string             type;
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
struct CallToolResult
{
    OptResultMetaObject     _meta;
    std::string             resultType;
    ContentBlocks           content;
    OptMapJSONObject        structuredContent;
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
    using Response          = CallToolResult;  // or InputRequiredResult | CallToolResult;
};


}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::InputSchema,                 schema, type);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::OutputSchema,                schema);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ToolAnnotations,             title, readOnlyHint, destructiveHint, idempotentHint, openWorldHint);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::Tool,                        icons, name, title, description, inputSchema, outputSchema, annotations, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ListToolsResult,             tools, resultType, nextCursor, cacheScope, ttlMs, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ListToolsResultDecode,       tools, resultType, nextCursor, cacheScope, ttlMs, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::CallToolRequestParams,       _meta, inputResponses, requestState, name, arguments);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::CallToolResult,              _meta, resultType, content, structuredContent, isError);

ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Json::InputSchema, {"schema", "$schema"});

#endif
