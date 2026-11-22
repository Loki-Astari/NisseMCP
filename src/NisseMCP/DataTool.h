#ifndef THORSANVIL_NISSE_MCP_JSON_TOOL_H
#define THORSANVIL_NISSE_MCP_JSON_TOOL_H

#include "NisseMCPConfig.h"
#include "DataCommon.h"
#include "DataContent.h"

#include "ThorSerialize/Traits.h"
#include "ThorSerialize/SerUtil.h"
#include "ThorSerialize/JsonThor.h"

#include <functional>
#include <string>
#include <type_traits>
#include <variant>

namespace ThorsAnvil::Nisse::MCP::Data
{

enum class Type      {String, Boolean, Integer, Number, Array, Object, Null};
using OptType = std::optional<Type>;
using Types = std::vector<Type>;
using ListType = std::initializer_list<Type>;

enum StringFormat   {None, Uri};
using OptStringFormat = std::optional<StringFormat>;

class PODValueSerializer;
class PODValue
{
    public:
    using PrintableType = std::variant<std::string, bool, long, double, JSONObject>;
    private:
    Type               type;
    PrintableType      value;
    friend class PODValueSerializer;

    Data::Type checkJsonObjectIsArrayOrObject(JSONObject& v){std::string_view view = v.getView(); return view.size() != 0 && view[0] == '[' ? Type::Array : Type::Object;}

    public:
        PODValue()               : type{Type::Null}, value{0} {}
        PODValue(PODValue const&)             = default;
        PODValue(PODValue&&)                  = default;
        PODValue& operator=(PODValue const&)  = default;
        PODValue& operator=(PODValue&&)       = default;

        PODValue(std::string v)  : type{Type::String},  value{std::move(v)} {}
        PODValue(char const* v)  : type{Type::String},  value{std::move(v)} {}
        PODValue(bool v)         : type{Type::Boolean}, value{v} {}
        PODValue(long v)         : type{Type::Integer}, value{v} {}
        PODValue(double v)       : type{Type::Number},  value{v} {}
        PODValue(std::nullptr_t) : type{Type::Null},    value{0} {}
        PODValue(JSONObject v)   : type{checkJsonObjectIsArrayOrObject(v)},  value{std::move(v)} {}

        PODValue& operator=(std::string v)   {type = Type::String;    value = std::move(v);return *this;}
        PODValue& operator=(char const* v)   {type = Type::String;    value = std::move(v);return *this;}
        PODValue& operator=(bool v)          {type = Type::Boolean;   value = v;return *this;}
        PODValue& operator=(long v)          {type = Type::Integer;   value = v;return *this;}
        PODValue& operator=(double v)        {type = Type::Number;    value = v;return *this;}

        bool operator==(PODValue const& rhs) const {return type == rhs.type && value == rhs.value;}

        PrintableType&       getValue()         {return value;}
        PrintableType const& getValue() const   {return value;}
};
template<typename T>
requires std::is_same_v<std::remove_const_t<T>, PODValue>
ThorsAnvil::Serialize::GetPrintableType_t<T>& streamableValue(T& object) {return object.getValue();}

class PODValueSerializer: public ThorsAnvil::Serialize::CustomSerializer
{
    public:
        template<typename T>
        static void readCustom(ThorsAnvil::Serialize::DeSerializer& /*parent*/, ThorsAnvil::Serialize::ParserInterface& parser, T& object)
        {
            auto token = parser.getToken();
            if (token != ThorsAnvil::Serialize::ParserToken::Value) {
                ThorsLogAndThrowDebug(std::runtime_error, "ThorsAnvil::Nisse::MCP::IdSerializer", "readCustom", "Expected Value! Got: ", ThorsAnvil::Serialize::jsonExporter(token));
            }
            switch (parser.peekType())
            {
                case ThorsAnvil::Serialize::ValueType::Bool:    {bool value;        parser.getValue(value);object.type = Type::Boolean;   object.value = value;break;}
                case ThorsAnvil::Serialize::ValueType::String:  {std::string value; parser.getValue(value);object.type = Type::String;    object.value = value;break;}
                case ThorsAnvil::Serialize::ValueType::Number:
                {
                    double value;
                    parser.getValue(value);
                    if (value == static_cast<long>(value)) {
                        object.type = Type::Integer;
                        object.value = static_cast<long>(value);
                    }
                    else {
                        object.type = Type::Number;
                        object.value = value;
                    }
                    break;
                }
                default:
                    ThorsLogAndThrowDebug(std::runtime_error, "ThorsAnvil::Nisse::MCP::IdSerializer", "readCustom", "Expected integer or string for id");
            }
        }
};
using OptPODValue = std::optional<PODValue>;
using PODValueMap = std::map<std::string, PODValue>;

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
    Type                    type            = Type::Null;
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
    OptType                 type;
    OptString               description;
    OptPODValue             defaultValue;       // Type coresponds to "type"                "defaultValue" => "default"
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
using OptProperty = std::optional<Property>;
using Properties = std::map<std::string, Property>;
using OptProperties = std::optional<Properties>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#tool-inputschema
struct InputSchema
{
    OptString               schema;     // PODValue "https://json-schema.org/draft/2020-12/schema" (for MCP Version 2026-07-29)
    Type                    type        = Type::Object;    // Should be Object always
    Properties              properties;
    OptStrings              required;
    OptBool                 additionalProperties;

    // TODO [key: string]: unknown;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#tool-outputschema
struct OutputSchema
{
    OptString               schema;
    OptType                 type;       // Should be Object always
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
    ResultType              resultType      = ResultType::complete;
    OptString               nextCursor;
    CacheScope              cacheScope      = CacheScope::Public;
    long                    ttlMs           = 60'0000;
    OptResultMetaObject     _meta;
    // TODO [key: string]: unknown;
};
struct ListToolsResultDecode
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
    OptMapJSONObject        arguments;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#calltoolresult
template<typename T>
struct CallToolResult
{
    OptResultMetaObject     _meta;
    ResultType              resultType      = ResultType::complete;
    ContentBlocks           content;
    T                       structuredContent;
    OptBool                 isError;
    // TODO [key: string]: unknown;
};

}

ThorsAnvil_MakeTraitCustomSerialize(ThorsAnvil::Nisse::MCP::Data::PODValue, ThorsAnvil::Nisse::MCP::Data::PODValueSerializer);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ValueOption,                 constValue, title);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::SubProperty,                 type, enumValue, anyOf);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::Property,                    type, description, defaultValue, enumValue, enumNames, minimum, maximum, maxLength, format, xMCPHeader, items, anyOf, oneOf, meta, optional, title);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::InputSchema,                 schema, type, properties, required, additionalProperties);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::OutputSchema,                schema, type, properties, required, additionalProperties);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ToolAnnotations,             title, readOnlyHint, destructiveHint, idempotentHint, openWorldHint);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::Tool,                        icons, name, title, description, inputSchema, outputSchema, annotations, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ListToolsResult,             tools, resultType, nextCursor, cacheScope, ttlMs, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ListToolsResultDecode,       tools, resultType, nextCursor, cacheScope, ttlMs, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::CallToolRequestParams,       _meta, inputResponses, requestState, name, arguments);
ThorsAnvil_Template_MakeTrait(1, ThorsAnvil::Nisse::MCP::Data::CallToolResult,  _meta, resultType, content, structuredContent, isError);

ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Data::ValueOption, {"constValue", "const"});
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Data::SubProperty, {"enumValue", "enum"});
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Data::InputSchema, {"schema", "$schema"});
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Data::OutputSchema, {"schema", "$schema"});
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Data::Property, {"defaultValue", "default"}, {"enumValue", "enum"}, {"xMCPHeader", "x-mcp-header"});

ThorsAnvil_MakeEnumAlt(ThorsAnvil::Nisse::MCP::Data::StringFormat, "none", "uri");
ThorsAnvil_MakeEnumAlt(ThorsAnvil::Nisse::MCP::Data::Type, "string", "boolean", "integer", "number", "array", "object", "null");

#endif
