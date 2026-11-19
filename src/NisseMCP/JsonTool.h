#ifndef THORSANVIL_NISSE_MCP_JSON_TOOL_H
#define THORSANVIL_NISSE_MCP_JSON_TOOL_H

#include "NisseMCPConfig.h"
#include "JsonCommon.h"
#include "JsonContent.h"
#include "ThorSerialize/Traits.h"
#include "ThorSerialize/SerUtil.h"
#include "ThorSerialize/JsonThor.h"

#include <functional>
#include <string>
#include <type_traits>
#include <variant>

namespace ThorsAnvil::Nisse::MCP::Json
{

enum InputType      {String, Boolean, Integer, Number, Array, Object, Null};
using OptInputType = std::optional<InputType>;

enum StringFormat   {None, Uri};
using OptStringFormat = std::optional<StringFormat>;

class DefaultSerializer;
class Default
{
    InputType                                       type;
    std::variant<std::string, bool, long, double>   value;
    friend class DefaultSerializer;
    public:
        Default()               : type{Integer}, value{0} {}
        Default(Default const&)             = default;
        Default(Default&&)                  = default;
        Default& operator=(Default const&)  = default;
        Default& operator=(Default&&)       = default;

        Default(std::string v)  : type{String},  value{std::move(v)} {}
        Default(bool v)         : type{Boolean}, value{v} {}
        Default(long v)         : type{Integer}, value{v} {}
        Default(double v)       : type{Number},  value{v} {}

        Default& operator=(std::string v)   {type = String;    value = std::move(v);return *this;}
        Default& operator=(bool v)          {type = Boolean;   value = v;return *this;}
        Default& operator=(long v)          {type = Integer;   value = v;return *this;}
        Default& operator=(double v)        {type = Number;    value = v;return *this;}
};
class DefaultSerializer
{
    struct IdWriter
    {
        ThorsAnvil::Serialize::Serializer&          parent;
        ThorsAnvil::Serialize::PrinterInterface&    printer;
        template<typename T>
        void operator()(T const& val) const
        {
            using Base = std::remove_cvref_t<T>;
            using Traits = ThorsAnvil::Serialize::Traits<Base>;
            Base const& val1 =  std::any_cast<Base>(val);
            ThorsAnvil::Serialize::SerializerForBlock<Traits::type, Base> serializer(parent, printer, val1);
            serializer.printMembers();
        }
    };
    struct IdSizer
    {
        ThorsAnvil::Serialize::PrinterInterface&    printer;
        template<typename T>
        std::size_t operator()(T const& val) const
        {
            using Base = std::remove_cvref_t<T>;
            using Traits = ThorsAnvil::Serialize::Traits<Base>;
            return Traits::getPrintSize(printer, val, true);
        }
    };
    public:
        template<typename T>
        static std::size_t getPrintSize(ThorsAnvil::Serialize::PrinterInterface& printer, T const& object)
        {
            return std::visit(IdSizer{printer}, object.value);
        }
        template<typename T>
        static void writeCustom(ThorsAnvil::Serialize::Serializer& parent, ThorsAnvil::Serialize::PrinterInterface& printer, T const& object)
        {
            std::visit(IdWriter{parent, printer}, object.value);
        }
        template<typename T>
        static void readCustom(ThorsAnvil::Serialize::DeSerializer& /*parent*/, ThorsAnvil::Serialize::ParserInterface& parser, T& object)
        {
            auto token = parser.getToken();
            if (token != ThorsAnvil::Serialize::ParserToken::Value) {
                ThorsLogAndThrowDebug(std::runtime_error, "ThorsAnvil::Nisse::MCP::IdSerializer", "readCustom", "Expected Value! Got: ", ThorsAnvil::Serialize::jsonExporter(token));
            }
            switch (parser.peekType())
            {
                case ThorsAnvil::Serialize::ValueType::Bool:    {bool value;        parser.getValue(value);object.type = Boolean;   object.value = value;break;}
                case ThorsAnvil::Serialize::ValueType::String:  {std::string value; parser.getValue(value);object.type = String;    object.value = value;break;}
                case ThorsAnvil::Serialize::ValueType::Number:
                {
                    double value;
                    parser.getValue(value);
                    if (value == static_cast<long>(value)) {
                        object.type = Integer;
                        object.value = static_cast<long>(value);
                    }
                    else {
                        object.type = Number;
                        object.value = value;
                    }
                    break;
                }
                default:
                    ThorsLogAndThrowDebug(std::runtime_error, "ThorsAnvil::Nisse::MCP::IdSerializer", "readCustom", "Expected integer or string for id");
            }
        }
};
using OptDefault = std::optional<Default>;

struct ValueOption
{
    std::string             constValue;         //                                          "constValue" => "const"
    std::string             title;
};
using ValueOptions = std::vector<ValueOption>;
using OptValueOptions = std::optional<ValueOptions>;

struct SubProperty
{
    InputType               type;
    OptStrings              enumValue;          // Type is "string"                         "enumValue"    => "enum
    OptValueOptions         anyOf;
};
using OptSubProperty = std::optional<SubProperty>;
using SubProperties = std::vector<SubProperty>;
using OptSubProperties = std::optional<SubProperties>;

using MetaInfo = std::map<std::string, std::string>;
using OptMetaInfo = std::optional<MetaInfo>;

struct Property
{
    OptInputType            type;
    OptString               description;
    OptDefault              defaultValue;       // Type coresponds to "type"                "defaultValue" => "default"
    OptStrings              enumValue;          // Type is "string"                         "enumValue"    => "enum
    OptStrings              enumNames;          // This is a display values for the enumValues field.
    OptLong                 minimum;            // Type "number/integer"
    OptLong                 maximum;            // Type "number/integer"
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
using Properties = std::map<std::string, Property>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#tool-inputschema
struct InputSchema
{
    OptString               schema;     // Default "https://json-schema.org/draft/2020-12/schema" (for MCP Version 2026-07-29)
    InputType               type;       // Should be Object always
    Properties              properties;
    OptStrings              required;
    OptBool                 additionalProperties;

    // TODO [key: string]: unknown;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#tool-outputschema
struct OutputSchema
{
    OptString               schema;
    OptInputType            type;       // Should be Object always
    Properties              properties;
    OptStrings              required;
    OptBool                 additionalProperties;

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

ThorsAnvil_MakeTraitCustomSerialize(ThorsAnvil::Nisse::MCP::Json::Default, ThorsAnvil::Nisse::MCP::Json::DefaultSerializer);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ValueOption,                 constValue, title);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::SubProperty,                 type, enumValue, anyOf);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::Property,                    type, description, defaultValue, enumValue, enumNames, minimum, maximum, maxLength, format, xMCPHeader, items, anyOf, oneOf, meta, optional, title);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::InputSchema,                 schema, type, properties, required, additionalProperties);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::OutputSchema,                schema, type, properties, required, additionalProperties);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ToolAnnotations,             title, readOnlyHint, destructiveHint, idempotentHint, openWorldHint);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::Tool,                        icons, name, title, description, inputSchema, outputSchema, annotations, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ListToolsResult,             tools, resultType, nextCursor, cacheScope, ttlMs, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ListToolsResultDecode,       tools, resultType, nextCursor, cacheScope, ttlMs, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::CallToolRequestParams,       _meta, inputResponses, requestState, name, arguments);
ThorsAnvil_Template_MakeTrait(1, ThorsAnvil::Nisse::MCP::Json::CallToolResult,  _meta, resultType, content, structuredContent, isError);

ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Json::ValueOption, {"constValue", "const"});
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Json::SubProperty, {"enumValue", "enum"});
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Json::InputSchema, {"schema", "$schema"});
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Json::OutputSchema, {"schema", "$schema"});
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Json::Property, {"defaultValue", "default"}, {"enumValue", "enum"}, {"xMCPHeader", "x-mcp-header"});

ThorsAnvil_MakeEnumAlt(ThorsAnvil::Nisse::MCP::Json::StringFormat, "none", "uri");
ThorsAnvil_MakeEnumAlt(ThorsAnvil::Nisse::MCP::Json::InputType, "string", "boolean", "integer", "number", "array", "object", "null");

#endif
