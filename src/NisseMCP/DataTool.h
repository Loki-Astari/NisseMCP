#ifndef THORSANVIL_NISSE_MCP_DATA_TOOL_H
#define THORSANVIL_NISSE_MCP_DATA_TOOL_H

#include "NisseMCPConfig.h"
#include "DataCommon.h"
#include "DataContent.h"
#include "PODValue.h"
#include "MapPODValue.h"

#include "ThorSerialize/Traits.h"

#include <string>
#include <vector>
#include <map>
#include <initializer_list>
#include <tuple>
#include <optional>
#include <type_traits>

namespace ThorsAnvil::Nisse::MCP::Data
{

template<typename T>
struct IsContentBlock: std::bool_constant<std::is_same_v<std::decay_t<T>, ContentBlock>>
{};
using RangeContentBlock = RangeLink<IsContentBlock>;

struct ValueOption
{
    std::string             constValue;         //                                          "constValue" => "const"
    std::string             title;

    bool operator==(ValueOption const& rhs) const {return std::tie(constValue, title) == std::tie(rhs.constValue, rhs.title);}
};
using ListValueOption = std::initializer_list<ValueOption>;
using ValueOptions = std::vector<ValueOption>;
using OptValueOptions = std::optional<ValueOptions>;

struct SubProperty
{
    PODType                 type            = PODType::Null;
    OptStrings              enumValue;          // Type is "string"                         "enumValue"    => "enum
    OptValueOptions         anyOf;

    bool operator==(SubProperty const& rhs) const {return std::tie(type, enumValue, anyOf) == std::tie(rhs.type, rhs.enumValue, rhs.anyOf);}
};
using OptSubProperty = std::optional<SubProperty>;
using ListSubProperty = std::initializer_list<SubProperty>;
using SubProperties = std::vector<SubProperty>;
using OptSubProperties = std::optional<SubProperties>;

using MetaInfo = std::map<std::string, std::string>;
using OptMetaInfo = std::optional<MetaInfo>;

struct Property
{
    OptPODType              type;
    OptString               description;
    OptPODValue             defaultValue;       // Type coresponds to "type"                "defaultValue" => "default"
    OptPODValues            defaultArray;       //
    OptStrings              enumValue;          // Type is "string"                         "enumValue"    => "enum
    OptStrings              enumNames;          // This is a display values for the enumValues field.
    OptLong                 minimum;            // Type "number/integer"
    OptLong                 maximum;            // Type "number/integer"
    OptLong                 minItems;           // Type integer
    OptLong                 maxItems;           // Type integer
    OptLong                 maxLength;          // Type "string"
    OptStringFormat         format;             // "uri"{Type "string"}
    OptString               xMCPHeader;         // ??
    OptSubProperty          items;              // When type is Array
    OptSubProperties        anyOf;              // Can be used as alternative to type.
    OptValueOptions         oneOf;
    OptMetaInfo             meta;
    OptBool                 optional;
    OptString               title;
};
using OptProperty = std::optional<Property>;
using Properties = std::vector<std::pair<std::string, Property>>;
using OptProperties = std::optional<Properties>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#tool-inputschema
struct InputSchema
{
    OptString               schema;     // PODValue "https://json-schema.org/draft/2020-12/schema" (for MCP Version 2026-07-29)
    PODType                 type        = PODType::Object;    // Should be Object always
    Properties              properties;
    OptStrings              required;
    OptBool                 additionalProperties;

    // TODO [key: string]: unknown;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#tool-outputschema
struct OutputSchema
{
    OptString               schema;
    OptPODType              type;       // Should be Object always
    Properties              properties;
    OptStrings              required;
    OptBool                 additionalProperties;

    // TODO [key: string]: unknown;
};
using OptOutputSchema = std::optional<OutputSchema>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#elicitrequestformparams
struct RequestSchema
{
    OptString               schema;     // $schema
    PODType                 type;       // “object”;
    Properties              properties; //  { [key: string]: PrimitiveSchemaDefinition };
    OptStrings              required;   // ?: string[];
};
using OptRequestSchema = std::optional<RequestSchema>;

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
using RefTools = std::vector<Ref<Tool>>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#listtoolsresult
struct ListToolsResultOut
{
    RefTools                tools;
    ResultType              resultType      = ResultType::complete;
    OptString               nextCursor;
    CacheScope              cacheScope      = CacheScope::Public;
    long                    ttlMs           = 60'0000;
    OptCRefResultMetaObject _meta;
    // TODO [key: string]: unknown;
};
struct ListToolsResultIn
{
    Tools                   tools;
    ResultType              resultType      = ResultType::complete;
    OptString               nextCursor;
    CacheScope              cacheScope      = CacheScope::Public;
    long                    ttlMs           = 60'000;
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
    OptMapPODValue          arguments;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#calltoolresult
// Output (does not store data) with no structured data.
struct CallToolResultOut
{
    OptCRefResultMetaObject _meta;
    ResultType              resultType      = ResultType::complete;
    RangeContentBlock       content;
    OptBool                 isError;
    // TODO [key: string]: unknown;
};
// Output (does not store data) with structured data.
template<typename T>
struct CallToolStructuredResultOut
{
    OptCRefResultMetaObject _meta;
    ResultType              resultType      = ResultType::complete;
    RangeContentBlock       content;
    CRef<T>                 structuredContent;
    OptBool                 isError;
    // TODO [key: string]: unknown;
};
// Input (allocates storage) will read data from input stream.
struct CallToolResultIn
{
    OptResultMetaObject     _meta;
    ResultType              resultType      = ResultType::complete;
    ContentBlocks           content;
    OptBool                 isError;
    // TODO [key: string]: unknown;
};
template<typename T>
struct CallToolStructuredResultIn
{
    OptResultMetaObject     _meta;
    ResultType              resultType      = ResultType::complete;
    ContentBlocks           content;
    T                       structuredContent;
    OptBool                 isError;
    // TODO [key: string]: unknown;
};

}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ValueOption,                             constValue, title);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::SubProperty,                             type, enumValue, anyOf);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::Property,                                title, type, format, description, minimum, minItems, maximum, maxItems, enumValue, enumNames, items, oneOf, defaultValue, defaultArray, maxLength, xMCPHeader, anyOf, meta, optional);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::InputSchema,                             schema, type, properties, required, additionalProperties);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::OutputSchema,                            schema, type, properties, required, additionalProperties);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::RequestSchema,                           schema, type, properties, required);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ToolAnnotations,                         title, readOnlyHint, destructiveHint, idempotentHint, openWorldHint);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::Tool,                                    icons, name, title, description, inputSchema, outputSchema, annotations, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ListToolsResultOut,                      tools, resultType, nextCursor, cacheScope, ttlMs, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ListToolsResultIn,                       tools, resultType, nextCursor, cacheScope, ttlMs, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::CallToolRequestParams,                   _meta, inputResponses, requestState, name, arguments);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::CallToolResultOut,                       _meta, resultType, content, isError);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::CallToolResultIn,                        _meta, resultType, content, isError);
ThorsAnvil_Template_MakeTrait(1, ThorsAnvil::Nisse::MCP::Data::CallToolStructuredResultIn,  _meta, resultType, content, structuredContent, isError);
ThorsAnvil_Template_MakeTrait(1, ThorsAnvil::Nisse::MCP::Data::CallToolStructuredResultOut, _meta, resultType, content, structuredContent, isError);

ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Data::ValueOption, {"constValue", "const"});
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Data::SubProperty, {"enumValue", "enum"});
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Data::InputSchema, {"schema", "$schema"});
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Data::OutputSchema, {"schema", "$schema"});
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Data::RequestSchema, {"schema", "$schema"});
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Data::Property, {"defaultValue", "default"}, {"defaultArray", "default"}, {"enumValue", "enum"}, {"xMCPHeader", "x-mcp-header"});

ThorsAnvil_MakeEnumAlt(ThorsAnvil::Nisse::MCP::Data::StringFormat, "none", "uri", "email", "date", "date-time");

#endif
