#include <gtest/gtest.h>
#include "DataTool.h"
#include "ThorSerialize/JsonThor.h"

using namespace ThorsAnvil::Nisse::MCP::Data;

TEST(DataToolTest, PODValueDefault)
{
    PODValue    valuePOD;
    auto&       value = valuePOD.getValue();
    EXPECT_EQ(nullptr, std::get<int*>(value));
}

TEST(DataToolTest, PODValueString)
{
    PODValue    valuePOD("Hi There");
    auto&       value = valuePOD.getValue();
    EXPECT_EQ("Hi There", std::get<std::string>(value));

    valuePOD = "Twist";
    EXPECT_EQ("Twist", std::get<std::string>(value));
}

TEST(DataToolTest, PODValueBool)
{
    PODValue    valuePOD(true);
    auto&       value = valuePOD.getValue();
    EXPECT_EQ(true, std::get<bool>(value));

    valuePOD = false;
    EXPECT_EQ(false, std::get<bool>(value));


}

TEST(DataToolTest, PODValueLong)
{
    PODValue    valuePOD(123L);
    auto&       value = valuePOD.getValue();
    EXPECT_EQ(123, std::get<long>(value));

    valuePOD = 345L;
    EXPECT_EQ(345, std::get<long>(value));
}

TEST(DataToolTest, PODValueDouble)
{
    PODValue    valuePOD(123.5);
    auto&       value = valuePOD.getValue();
    EXPECT_EQ(123.5, std::get<double>(value));

    valuePOD = 345.5;
    EXPECT_EQ(345.5, std::get<double>(value));
}

TEST(DataToolTest, PODValueCOPY)
{
    PODValue    valuePOD1(5L);
    PODValue    valuePOD2(valuePOD1);
    auto&       value = valuePOD2.getValue();
    EXPECT_EQ(5, std::get<long>(value));

    valuePOD2 = PODValue("Hi There");
    EXPECT_EQ("Hi There", std::get<std::string>(value));
}

TEST(DataToolTest, SerializeLong)
{
    PODValue    valuePOD(123L);

    std::stringstream out;
    bool test = false;
    if (out << ThorsAnvil::Serialize::jsonExporter(valuePOD)) {
        test = true;
    }
    EXPECT_TRUE(test);

    EXPECT_EQ("123", out.str());

    std::stringstream   in("456");
    if (in >> ThorsAnvil::Serialize::jsonImporter(valuePOD)) {
        test = false;
    }
    EXPECT_FALSE(test);

    EXPECT_EQ(456, std::get<long>(valuePOD.getValue()));
}

TEST(DataToolTest, SerializeBool)
{
    PODValue    valuePOD(true);

    std::stringstream out1;
    bool test = false;
    if (out1 << ThorsAnvil::Serialize::jsonExporter(valuePOD)) {
        test = true;
    }
    EXPECT_TRUE(test);
    EXPECT_EQ("true", out1.str());

    std::stringstream out2;
    if (out2 << ThorsAnvil::Serialize::jsonExporter(PODValue{false})) {
        test = false;
    }
    EXPECT_FALSE(test);
    EXPECT_EQ("false", out2.str());

    std::stringstream   in1("true");
    in1 >> ThorsAnvil::Serialize::jsonImporter(valuePOD);
    EXPECT_EQ(true, std::get<bool>(valuePOD.getValue()));

    std::string{"false"} >> ThorsAnvil::Serialize::jsonImporter(valuePOD);
    EXPECT_EQ(false, std::get<bool>(valuePOD.getValue()));
}

TEST(DataToolTest, SerializeDouble)
{
    PODValue    valuePOD(123.5);

    std::stringstream out;
    bool test = false;
    if (out << ThorsAnvil::Serialize::jsonExporter(valuePOD)) {
        test = true;
    }
    EXPECT_TRUE(test);
    EXPECT_EQ("123.5", out.str());

    std::stringstream   in("456.5");
    if (in >> ThorsAnvil::Serialize::jsonImporter(valuePOD)) {
        test = false;
    }
    EXPECT_FALSE(test);
    EXPECT_EQ(456.5, std::get<double>(valuePOD.getValue()));
}

TEST(DataToolTest, SerializeString)
{
    PODValue    valuePOD("This is a time to test a string");

    std::stringstream out;
    bool test = false;
    if (out << ThorsAnvil::Serialize::jsonExporter(valuePOD)) {
        test = true;
    }
    EXPECT_TRUE(test);
    EXPECT_EQ(R"("This is a time to test a string")", out.str());

    std::stringstream   in(R"("Text to read")");
    if (in >> ThorsAnvil::Serialize::jsonImporter(valuePOD)) {
        test = false;
    }
    EXPECT_FALSE(test);
    EXPECT_EQ("Text to read", std::get<std::string>(valuePOD.getValue()));
}

TEST(DataToolTest, SerializeStructure)
{
    PODValue            valuePOD;
    std::stringstream   in(R"({"field1":123})");
    bool test = false;
    if (in >> ThorsAnvil::Serialize::jsonImporter(valuePOD)) {
        test = true;
    }
    EXPECT_TRUE(test);
    EXPECT_EQ(PODType::Object, valuePOD.getType());
}




#if 0
using OptPODValue = std::optional<PODValue>;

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
    OptPODValue              defaultValue;       // Type coresponds to "type"                "defaultValue" => "default"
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
    OptString               schema;     // PODValue "https://json-schema.org/draft/2020-12/schema" (for MCP Version 2026-07-29)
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
ThorsAnvil_MakeEnumAlt(ThorsAnvil::Nisse::MCP::Data::InputType, "string", "boolean", "integer", "number", "array", "object", "null");

#endif
