#include <gtest/gtest.h>
#include "DataTool.h"
#include "PODValue.h"
#include "Schema.h"

using namespace std::string_literals;
using namespace ThorsAnvil::Nisse;

TEST(SchemaTest, SchemaWithURLToInput)
{
    MCP::Data::InputSchema inputSchema = MCP::Schema{"https://json-schema.org/draft/2020-12/schema/456"};

    EXPECT_EQ("https://json-schema.org/draft/2020-12/schema/456", inputSchema.schema);
    EXPECT_EQ(MCP::Data::PODType::Object, inputSchema.type);
    EXPECT_FALSE(inputSchema.additionalProperties.has_value());
    EXPECT_FALSE(inputSchema.required.has_value());
    EXPECT_TRUE(inputSchema.properties.size() == 0);
}

TEST(SchemaTest, SchemaDefaultToInput)
{
    MCP::Data::InputSchema inputSchema = MCP::Schema{};

    EXPECT_EQ("https://json-schema.org/draft/2020-12/schema", inputSchema.schema);
    EXPECT_EQ(MCP::Data::PODType::Object, inputSchema.type);
    EXPECT_FALSE(inputSchema.additionalProperties.has_value());
    EXPECT_FALSE(inputSchema.required.has_value());
    EXPECT_TRUE(inputSchema.properties.size() == 0);
}

TEST(SchemaTest, SchemaOutputTypeDoesNotAffectInputType)
{
    MCP::Data::InputSchema inputSchema = MCP::Schema{}.setOutputType(MCP::Data::PODType::Number);

    EXPECT_EQ("https://json-schema.org/draft/2020-12/schema", inputSchema.schema);
    EXPECT_EQ(MCP::Data::PODType::Object, inputSchema.type);
    EXPECT_FALSE(inputSchema.additionalProperties.has_value());
    EXPECT_FALSE(inputSchema.required.has_value());
    EXPECT_TRUE(inputSchema.properties.size() == 0);
}

TEST(SchemaTest, SchemaWithURLToOutput)
{
    MCP::Data::OutputSchema outputSchema = MCP::Schema{"https://json-schema.org/draft/2020-12/schema/897"};

    EXPECT_EQ("https://json-schema.org/draft/2020-12/schema/897", outputSchema.schema);
    EXPECT_FALSE(outputSchema.type.has_value());
    EXPECT_FALSE(outputSchema.additionalProperties.has_value());
    EXPECT_FALSE(outputSchema.required.has_value());
    EXPECT_TRUE(outputSchema.properties.size() == 0);
}

TEST(SchemaTest, SchemaDefaultToOutput)
{
    MCP::Data::OutputSchema outputSchema = MCP::Schema{};

    EXPECT_EQ("https://json-schema.org/draft/2020-12/schema", outputSchema.schema);
    EXPECT_FALSE(outputSchema.type.has_value());
    EXPECT_FALSE(outputSchema.additionalProperties.has_value());
    EXPECT_FALSE(outputSchema.required.has_value());
    EXPECT_TRUE(outputSchema.properties.size() == 0);
}

TEST(SchemaTest, SchemaOutputTypeUsed)
{
    MCP::Data::OutputSchema outputSchema = MCP::Schema{}.setOutputType(MCP::Data::PODType::Number);

    EXPECT_EQ("https://json-schema.org/draft/2020-12/schema", outputSchema.schema);
    ASSERT_TRUE(outputSchema.type.has_value());
    EXPECT_EQ(MCP::Data::PODType::Number, outputSchema.type.value());
    EXPECT_FALSE(outputSchema.additionalProperties.has_value());
    EXPECT_FALSE(outputSchema.required.has_value());
    EXPECT_TRUE(outputSchema.properties.size() == 0);
}

TEST(SchemaTest, ToolEchoInputOriginal)
{
    MCP::Data::InputSchema inputSchema =
    {
        .schema = "https://json-schema.org/draft/2020-12/schema",
        .type = MCP::Data::PODType::Object,
    };
    using namespace std::string_literals;
    inputSchema.properties.emplace_back(std::pair<std::string, MCP::Data::Property>{"message"s, {.type = MCP::Data::PODType::String}});

    EXPECT_EQ("https://json-schema.org/draft/2020-12/schema", inputSchema.schema);
    EXPECT_EQ(MCP::Data::PODType::Object, inputSchema.type);
    EXPECT_FALSE(inputSchema.additionalProperties.has_value());
    EXPECT_FALSE(inputSchema.required.has_value());
    EXPECT_TRUE(inputSchema.properties.size() == 1);


    auto find = std::find_if(std::begin(inputSchema.properties), std::end(inputSchema.properties), [](auto const& item){return item.first == "message";});
    ASSERT_NE(std::end(inputSchema.properties), find);
    MCP::Data::Property& message = find->second;
    EXPECT_EQ(MCP::Data::PODType::String, message.type);

    EXPECT_FALSE(message.anyOf.has_value());
    EXPECT_FALSE(message.defaultValue.has_value());
    EXPECT_FALSE(message.description.has_value());
    EXPECT_FALSE(message.enumNames.has_value());
    EXPECT_FALSE(message.enumValue.has_value());
    EXPECT_FALSE(message.format.has_value());
    EXPECT_FALSE(message.items.has_value());
    EXPECT_FALSE(message.maximum.has_value());
    EXPECT_FALSE(message.minimum.has_value());
    EXPECT_FALSE(message.maxLength.has_value());
    EXPECT_FALSE(message.meta.has_value());
    EXPECT_FALSE(message.oneOf.has_value());
    EXPECT_FALSE(message.optional.has_value());
    EXPECT_FALSE(message.title.has_value());
    EXPECT_FALSE(message.xMCPHeader.has_value());
}

TEST(SchemaTest, ToolEchoInputSchema)
{
    MCP::Data::InputSchema inputSchema = MCP::Schema{"https://json-schema.org/draft/2020-12/schema"}
                                            .addProperty(MCP::Zod{"message", MCP::Data::PODType::String});

    EXPECT_EQ("https://json-schema.org/draft/2020-12/schema", inputSchema.schema);
    EXPECT_EQ(MCP::Data::PODType::Object, inputSchema.type);
    EXPECT_FALSE(inputSchema.additionalProperties.has_value());
    EXPECT_FALSE(inputSchema.required.has_value());
    EXPECT_TRUE(inputSchema.properties.size() == 1);


    auto find = std::find_if(std::begin(inputSchema.properties), std::end(inputSchema.properties), [](auto const& item){return item.first == "message";});
    ASSERT_NE(std::end(inputSchema.properties), find);
    MCP::Data::Property& message = find->second;
    EXPECT_EQ(MCP::Data::PODType::String, message.type);

    EXPECT_FALSE(message.anyOf.has_value());
    EXPECT_FALSE(message.defaultValue.has_value());
    EXPECT_FALSE(message.description.has_value());
    EXPECT_FALSE(message.enumNames.has_value());
    EXPECT_FALSE(message.enumValue.has_value());
    EXPECT_FALSE(message.format.has_value());
    EXPECT_FALSE(message.items.has_value());
    EXPECT_FALSE(message.maximum.has_value());
    EXPECT_FALSE(message.minimum.has_value());
    EXPECT_FALSE(message.maxLength.has_value());
    EXPECT_FALSE(message.meta.has_value());
    EXPECT_FALSE(message.oneOf.has_value());
    EXPECT_FALSE(message.optional.has_value());
    EXPECT_FALSE(message.title.has_value());
    EXPECT_FALSE(message.xMCPHeader.has_value());
}

TEST(SchemaTest, ToolGetHeaderParamsInputOriginal)
{
    MCP::Data::InputSchema inputSchema =
    {
        .schema = "https://json-schema.org/draft/2020-12/schema",
        .type = MCP::Data::PODType::Object,
        .required = {{"region"}},
        .additionalProperties = false,
    };
    inputSchema.properties.emplace_back(std::pair<std::string, MCP::Data::Property>{"region",
    {
        .type = MCP::Data::PODType::String,
        .description = "A region name, e.g. eu-west. Mirrored into the Mcp-Param-Region HTTP header.",
        .xMCPHeader = "Region"
    }});
    inputSchema.properties.emplace_back(std::pair<std::string, MCP::Data::Property>{"repeat",
    {
        .type = MCP::Data::PODType::Integer,
        .description = "How many times to repeat the region in the result (1-3)",
        .defaultValue = 1L,
        .minimum = 1,
        .maximum = 3,
    }});

    EXPECT_EQ("https://json-schema.org/draft/2020-12/schema", inputSchema.schema);
    EXPECT_EQ(MCP::Data::PODType::Object, inputSchema.type);
    EXPECT_EQ(false, inputSchema.additionalProperties.value_or(true));
    EXPECT_EQ(MCP::Strings{"region"}, inputSchema.required.value_or(std::vector<std::string>{}));
    EXPECT_TRUE(inputSchema.properties.size() == 2);


    auto find = std::find_if(std::begin(inputSchema.properties), std::end(inputSchema.properties), [](auto const& item){return item.first == "region";});
    ASSERT_NE(std::end(inputSchema.properties), find);
    MCP::Data::Property& region = find->second;
    EXPECT_EQ(MCP::Data::PODType::String, region.type);
    EXPECT_EQ("A region name, e.g. eu-west. Mirrored into the Mcp-Param-Region HTTP header.", region.description.value_or(""));
    EXPECT_EQ("Region", region.xMCPHeader.value_or(""));

    EXPECT_FALSE(region.anyOf.has_value());
    EXPECT_FALSE(region.defaultValue.has_value());
    EXPECT_FALSE(region.enumNames.has_value());
    EXPECT_FALSE(region.enumValue.has_value());
    EXPECT_FALSE(region.format.has_value());
    EXPECT_FALSE(region.items.has_value());
    EXPECT_FALSE(region.maximum.has_value());
    EXPECT_FALSE(region.minimum.has_value());
    EXPECT_FALSE(region.maxLength.has_value());
    EXPECT_FALSE(region.meta.has_value());
    EXPECT_FALSE(region.oneOf.has_value());
    EXPECT_FALSE(region.optional.has_value());
    EXPECT_FALSE(region.title.has_value());

    find = std::find_if(std::begin(inputSchema.properties), std::end(inputSchema.properties), [](auto const& item){return item.first == "repeat";});
    ASSERT_NE(std::end(inputSchema.properties), find);
    MCP::Data::Property& repeat = find->second;
    EXPECT_EQ(MCP::Data::PODType::Integer, repeat.type);
    EXPECT_EQ("How many times to repeat the region in the result (1-3)", repeat.description.value_or(""));
    EXPECT_EQ(MCP::Data::PODValue{1L}, repeat.defaultValue.value_or(1L));
    EXPECT_EQ(1, repeat.minimum.value_or(0));
    EXPECT_EQ(3, repeat.maximum.value_or(0));

    EXPECT_FALSE(repeat.anyOf.has_value());
    EXPECT_FALSE(repeat.enumNames.has_value());
    EXPECT_FALSE(repeat.enumValue.has_value());
    EXPECT_FALSE(repeat.format.has_value());
    EXPECT_FALSE(repeat.items.has_value());
    EXPECT_FALSE(repeat.maxLength.has_value());
    EXPECT_FALSE(repeat.meta.has_value());
    EXPECT_FALSE(repeat.oneOf.has_value());
    EXPECT_FALSE(repeat.optional.has_value());
    EXPECT_FALSE(repeat.title.has_value());
    EXPECT_FALSE(repeat.xMCPHeader.has_value());
}

TEST(SchemaTest, ToolGetHeaderParamsInputSchema)
{
    MCP::Data::InputSchema inputSchema = MCP::Schema{"https://json-schema.org/draft/2020-12/schema"}
                                                .allowAdditionalProperties(false)
                                                .addProperty(MCP::Zod{"region", MCP::Data::PODType::String}
                                                        .description("A region name, e.g. eu-west. Mirrored into the Mcp-Param-Region HTTP header.")
                                                        .xMCPHeader("Region")
                                                        .isRequired())
                                                .addProperty(MCP::Zod{"repeat", MCP::Data::PODType::Integer}
                                                        .description("How many times to repeat the region in the result (1-3)")
                                                        .defaultValue(1L)
                                                        .range(1, 3));

    EXPECT_EQ("https://json-schema.org/draft/2020-12/schema", inputSchema.schema);
    EXPECT_EQ(MCP::Data::PODType::Object, inputSchema.type);
    EXPECT_EQ(false, inputSchema.additionalProperties.value_or(true));
    EXPECT_EQ(MCP::Strings{"region"}, inputSchema.required.value_or(std::vector<std::string>{}));
    EXPECT_TRUE(inputSchema.properties.size() == 2);


    auto find = std::find_if(std::begin(inputSchema.properties), std::end(inputSchema.properties), [](auto const& item){return item.first == "region";});
    ASSERT_NE(std::end(inputSchema.properties), find);
    MCP::Data::Property& region = find->second;
    EXPECT_EQ(MCP::Data::PODType::String, region.type);
    EXPECT_EQ("A region name, e.g. eu-west. Mirrored into the Mcp-Param-Region HTTP header.", region.description.value_or(""));
    EXPECT_EQ("Region", region.xMCPHeader.value_or(""));

    EXPECT_FALSE(region.anyOf.has_value());
    EXPECT_FALSE(region.defaultValue.has_value());
    EXPECT_FALSE(region.enumNames.has_value());
    EXPECT_FALSE(region.enumValue.has_value());
    EXPECT_FALSE(region.format.has_value());
    EXPECT_FALSE(region.items.has_value());
    EXPECT_FALSE(region.maximum.has_value());
    EXPECT_FALSE(region.minimum.has_value());
    EXPECT_FALSE(region.maxLength.has_value());
    EXPECT_FALSE(region.meta.has_value());
    EXPECT_FALSE(region.oneOf.has_value());
    EXPECT_FALSE(region.optional.has_value());
    EXPECT_FALSE(region.title.has_value());

    find = std::find_if(std::begin(inputSchema.properties), std::end(inputSchema.properties), [](auto const& item){return item.first == "repeat";});
    ASSERT_NE(std::end(inputSchema.properties), find);
    MCP::Data::Property& repeat = find->second;
    EXPECT_EQ(MCP::Data::PODType::Integer, repeat.type);
    EXPECT_EQ("How many times to repeat the region in the result (1-3)", repeat.description.value_or(""));
    EXPECT_EQ(MCP::Data::PODValue{1L}, repeat.defaultValue.value_or(1L));
    EXPECT_EQ(1, repeat.minimum.value_or(0));
    EXPECT_EQ(3, repeat.maximum.value_or(0));

    EXPECT_FALSE(repeat.anyOf.has_value());
    EXPECT_FALSE(repeat.enumNames.has_value());
    EXPECT_FALSE(repeat.enumValue.has_value());
    EXPECT_FALSE(repeat.format.has_value());
    EXPECT_FALSE(repeat.items.has_value());
    EXPECT_FALSE(repeat.maxLength.has_value());
    EXPECT_FALSE(repeat.meta.has_value());
    EXPECT_FALSE(repeat.oneOf.has_value());
    EXPECT_FALSE(repeat.optional.has_value());
    EXPECT_FALSE(repeat.title.has_value());
    EXPECT_FALSE(repeat.xMCPHeader.has_value());
}

TEST(SchemaTest, ToolGetHeaderParamsOutputOriginal)
{
    MCP::Data::OutputSchema outputSchema =
    {
        .schema = "https://json-schema.org/draft/2020-12/schema",
        .type = MCP::Data::PODType::Object,
        .required = {{"region", "regionHeader", "repeated"}},
        .additionalProperties = false,
    };
    outputSchema.properties.emplace_back("region", MCP::Data::Property
    {
        .type = MCP::Data::PODType::String,
    });
    outputSchema.properties.emplace_back("regionHeader", MCP::Data::Property
    {
        .description = "The Mcp-Param-Region header the request carried, if any",
        .anyOf = {{{ .type = MCP::Data::PODType::String}, { .type = MCP::Data::PODType::Null }}},
    });
    outputSchema.properties.emplace_back("repeated", MCP::Data::Property
    {
        .type   = MCP::Data::PODType::Array,
        .items   = {{.type = MCP::Data::PODType::String}},
    });

    EXPECT_EQ("https://json-schema.org/draft/2020-12/schema", outputSchema.schema);
    EXPECT_EQ(MCP::Data::PODType::Object, outputSchema.type);
    EXPECT_EQ(false, outputSchema.additionalProperties.value_or(true));
    EXPECT_EQ("region", outputSchema.required.value_or(std::vector<std::string>{})[0]);
    EXPECT_EQ("regionHeader", outputSchema.required.value_or(std::vector<std::string>{})[1]);
    EXPECT_EQ("repeated", outputSchema.required.value_or(std::vector<std::string>{})[2]);
    EXPECT_TRUE(outputSchema.properties.size() == 3);


    auto find = std::find_if(std::begin(outputSchema.properties), std::end(outputSchema.properties), [](auto const& item){return item.first == "region";});
    ASSERT_NE(std::end(outputSchema.properties), find);
    MCP::Data::Property& region = find->second;
    EXPECT_EQ(MCP::Data::PODType::String, region.type);

    EXPECT_FALSE(region.anyOf.has_value());
    EXPECT_FALSE(region.defaultValue.has_value());
    EXPECT_FALSE(region.description.has_value());
    EXPECT_FALSE(region.enumNames.has_value());
    EXPECT_FALSE(region.enumValue.has_value());
    EXPECT_FALSE(region.format.has_value());
    EXPECT_FALSE(region.items.has_value());
    EXPECT_FALSE(region.maximum.has_value());
    EXPECT_FALSE(region.minimum.has_value());
    EXPECT_FALSE(region.maxLength.has_value());
    EXPECT_FALSE(region.meta.has_value());
    EXPECT_FALSE(region.oneOf.has_value());
    EXPECT_FALSE(region.optional.has_value());
    EXPECT_FALSE(region.title.has_value());
    EXPECT_FALSE(region.xMCPHeader.has_value());


    find = std::find_if(std::begin(outputSchema.properties), std::end(outputSchema.properties), [](auto const& item){return item.first == "regionHeader";});
    ASSERT_NE(std::end(outputSchema.properties), find);
    MCP::Data::Property& regionHeader = find->second;
    EXPECT_EQ("The Mcp-Param-Region header the request carried, if any", regionHeader.description.value_or(""));
    MCP::Data::SubProperties    prop{{
                                        MCP::Data::SubProperty{MCP::Data::PODType::String, {}, {}},
                                        MCP::Data::SubProperty{MCP::Data::PODType::Null, {}, {}}
                                    }};
    EXPECT_EQ(prop, regionHeader.anyOf.value_or(MCP::Data::SubProperties{}));

    EXPECT_FALSE(regionHeader.defaultValue.has_value());
    EXPECT_FALSE(regionHeader.enumNames.has_value());
    EXPECT_FALSE(regionHeader.enumValue.has_value());
    EXPECT_FALSE(regionHeader.format.has_value());
    EXPECT_FALSE(regionHeader.items.has_value());
    EXPECT_FALSE(regionHeader.maximum.has_value());
    EXPECT_FALSE(regionHeader.minimum.has_value());
    EXPECT_FALSE(regionHeader.maxLength.has_value());
    EXPECT_FALSE(regionHeader.meta.has_value());
    EXPECT_FALSE(regionHeader.oneOf.has_value());
    EXPECT_FALSE(regionHeader.optional.has_value());
    EXPECT_FALSE(regionHeader.title.has_value());
    EXPECT_FALSE(regionHeader.type.has_value());
    EXPECT_FALSE(regionHeader.xMCPHeader.has_value());


    find = std::find_if(std::begin(outputSchema.properties), std::end(outputSchema.properties), [](auto const& item){return item.first == "repeated";});
    ASSERT_NE(std::end(outputSchema.properties), find);
    MCP::Data::Property& repeated = find->second;
    EXPECT_EQ(MCP::Data::PODType::Array, repeated.type);
    MCP::Data::SubProperty  subProperty{MCP::Data::PODType::String, {}, {}};
    EXPECT_EQ(subProperty, repeated.items.value_or(MCP::Data::SubProperty{}));

    EXPECT_FALSE(repeated.anyOf.has_value());
    EXPECT_FALSE(repeated.defaultValue.has_value());
    EXPECT_FALSE(repeated.description.has_value());
    EXPECT_FALSE(repeated.enumNames.has_value());
    EXPECT_FALSE(repeated.enumValue.has_value());
    EXPECT_FALSE(repeated.format.has_value());
    EXPECT_FALSE(repeated.maximum.has_value());
    EXPECT_FALSE(repeated.minimum.has_value());
    EXPECT_FALSE(repeated.maxLength.has_value());
    EXPECT_FALSE(repeated.meta.has_value());
    EXPECT_FALSE(repeated.oneOf.has_value());
    EXPECT_FALSE(repeated.optional.has_value());
    EXPECT_FALSE(repeated.title.has_value());
    EXPECT_FALSE(repeated.xMCPHeader.has_value());
}

TEST(SchemaTest, ToolGetHeaderParamsOutputScheam)
{
    MCP::Data::OutputSchema outputSchema = MCP::Schema{"https://json-schema.org/draft/2020-12/schema"}
                                            .setOutputType(MCP::Data::PODType::Object)
                                            .allowAdditionalProperties(false)
                                            .addProperty(MCP::Zod{"region", MCP::Data::PODType::String}.isRequired())
                                            .addProperty(MCP::Zod{"regionHeader"}
                                                            .description("The Mcp-Param-Region header the request carried, if any")
                                                            .anyOf({MCP::Data::PODType::String, MCP::Data::PODType::Null})
                                                            .isRequired())
                                            .addProperty(MCP::Zod{"repeated", MCP::Data::PODType::Array}
                                                            .items(MCP::Data::PODType::String)
                                                            .isRequired());

    EXPECT_EQ("https://json-schema.org/draft/2020-12/schema", outputSchema.schema);
    ASSERT_TRUE(outputSchema.type.has_value());
    EXPECT_EQ(MCP::Data::PODType::Object, outputSchema.type);
    EXPECT_EQ(false, outputSchema.additionalProperties.value_or(true));
    EXPECT_EQ("region", outputSchema.required.value_or(MCP::Strings{{"No"}})[0]);
    EXPECT_EQ("regionHeader", outputSchema.required.value_or(std::vector<std::string>{})[1]);
    EXPECT_EQ("repeated", outputSchema.required.value_or(std::vector<std::string>{})[2]);
    EXPECT_TRUE(outputSchema.properties.size() == 3);


    auto find = std::find_if(std::begin(outputSchema.properties), std::end(outputSchema.properties), [](auto const& item){return item.first == "region";});
    ASSERT_NE(std::end(outputSchema.properties), find);
    MCP::Data::Property& region = find->second;
    EXPECT_EQ(MCP::Data::PODType::String, region.type);

    EXPECT_FALSE(region.anyOf.has_value());
    EXPECT_FALSE(region.defaultValue.has_value());
    EXPECT_FALSE(region.description.has_value());
    EXPECT_FALSE(region.enumNames.has_value());
    EXPECT_FALSE(region.enumValue.has_value());
    EXPECT_FALSE(region.format.has_value());
    EXPECT_FALSE(region.items.has_value());
    EXPECT_FALSE(region.maximum.has_value());
    EXPECT_FALSE(region.minimum.has_value());
    EXPECT_FALSE(region.maxLength.has_value());
    EXPECT_FALSE(region.meta.has_value());
    EXPECT_FALSE(region.oneOf.has_value());
    EXPECT_FALSE(region.optional.has_value());
    EXPECT_FALSE(region.title.has_value());
    EXPECT_FALSE(region.xMCPHeader.has_value());


    find = std::find_if(std::begin(outputSchema.properties), std::end(outputSchema.properties), [](auto const& item){return item.first == "regionHeader";});
    ASSERT_NE(std::end(outputSchema.properties), find);
    MCP::Data::Property& regionHeader = find->second;
    EXPECT_EQ("The Mcp-Param-Region header the request carried, if any", regionHeader.description.value_or(""));
    MCP::Data::SubProperties    prop{{
                                        MCP::Data::SubProperty{MCP::Data::PODType::String, {}, {}},
                                        MCP::Data::SubProperty{MCP::Data::PODType::Null, {}, {}}
                                    }};
    EXPECT_EQ(prop, regionHeader.anyOf.value_or(MCP::Data::SubProperties{}));

    EXPECT_FALSE(regionHeader.defaultValue.has_value());
    EXPECT_FALSE(regionHeader.enumNames.has_value());
    EXPECT_FALSE(regionHeader.enumValue.has_value());
    EXPECT_FALSE(regionHeader.format.has_value());
    EXPECT_FALSE(regionHeader.items.has_value());
    EXPECT_FALSE(regionHeader.maximum.has_value());
    EXPECT_FALSE(regionHeader.minimum.has_value());
    EXPECT_FALSE(regionHeader.maxLength.has_value());
    EXPECT_FALSE(regionHeader.meta.has_value());
    EXPECT_FALSE(regionHeader.oneOf.has_value());
    EXPECT_FALSE(regionHeader.optional.has_value());
    EXPECT_FALSE(regionHeader.title.has_value());
    EXPECT_FALSE(regionHeader.type.has_value());
    EXPECT_FALSE(regionHeader.xMCPHeader.has_value());


    find = std::find_if(std::begin(outputSchema.properties), std::end(outputSchema.properties), [](auto const& item){return item.first == "repeated";});
    ASSERT_NE(std::end(outputSchema.properties), find);
    MCP::Data::Property& repeated = find->second;
    EXPECT_EQ(MCP::Data::PODType::Array, repeated.type);
    MCP::Data::SubProperty  subProperty{MCP::Data::PODType::String, {}, {}};
    EXPECT_EQ(subProperty, repeated.items.value_or(MCP::Data::SubProperty{}));

    EXPECT_FALSE(repeated.anyOf.has_value());
    EXPECT_FALSE(repeated.defaultValue.has_value());
    EXPECT_FALSE(repeated.description.has_value());
    EXPECT_FALSE(repeated.enumNames.has_value());
    EXPECT_FALSE(repeated.enumValue.has_value());
    EXPECT_FALSE(repeated.format.has_value());
    EXPECT_FALSE(repeated.maximum.has_value());
    EXPECT_FALSE(repeated.minimum.has_value());
    EXPECT_FALSE(repeated.maxLength.has_value());
    EXPECT_FALSE(repeated.meta.has_value());
    EXPECT_FALSE(repeated.oneOf.has_value());
    EXPECT_FALSE(repeated.optional.has_value());
    EXPECT_FALSE(repeated.title.has_value());
    EXPECT_FALSE(repeated.xMCPHeader.has_value());
}

TEST(SchemaTest, ToolGetAnnotatedMessageInputOriginal)
{
    MCP::Data::InputSchema inputSchema =
    {
        .schema = "https://json-schema.org/draft/2020-12/schema",
        .type = MCP::Data::PODType::Object,
    };
    inputSchema.properties.emplace_back("messageType", MCP::Data::Property
    {
        .type = MCP::Data::PODType::String,
        .description = "Type of message to demonstrate different annotation patterns",
        .enumValue = {{"error", "success", "debug"}}
    });
    inputSchema.properties.emplace_back("includeImage", MCP::Data::Property
    {
        .type = MCP::Data::PODType::Boolean,
        .description = "Whether to include an example image",
        .defaultValue = false,
    });

    EXPECT_EQ("https://json-schema.org/draft/2020-12/schema", inputSchema.schema);
    EXPECT_EQ(MCP::Data::PODType::Object, inputSchema.type);
    EXPECT_FALSE(inputSchema.additionalProperties.has_value());
    EXPECT_FALSE(inputSchema.required.has_value());
    EXPECT_TRUE(inputSchema.properties.size() == 2);


    auto find = std::find_if(std::begin(inputSchema.properties), std::end(inputSchema.properties), [](auto const& item){return item.first == "messageType";});
    ASSERT_NE(std::end(inputSchema.properties), find);
    MCP::Data::Property& messageType = find->second;
    EXPECT_EQ(MCP::Data::PODType::String, messageType.type);
    EXPECT_EQ("Type of message to demonstrate different annotation patterns", messageType.description.value_or(""));
    EXPECT_EQ("error", messageType.enumValue.value()[0]);
    EXPECT_EQ("success", messageType.enumValue.value()[1]);
    EXPECT_EQ("debug", messageType.enumValue.value()[2]);

    EXPECT_FALSE(messageType.anyOf.has_value());
    EXPECT_FALSE(messageType.defaultValue.has_value());
    EXPECT_FALSE(messageType.enumNames.has_value());
    EXPECT_FALSE(messageType.format.has_value());
    EXPECT_FALSE(messageType.items.has_value());
    EXPECT_FALSE(messageType.maximum.has_value());
    EXPECT_FALSE(messageType.minimum.has_value());
    EXPECT_FALSE(messageType.maxLength.has_value());
    EXPECT_FALSE(messageType.meta.has_value());
    EXPECT_FALSE(messageType.oneOf.has_value());
    EXPECT_FALSE(messageType.optional.has_value());
    EXPECT_FALSE(messageType.title.has_value());
    EXPECT_FALSE(messageType.xMCPHeader.has_value());


    find = std::find_if(std::begin(inputSchema.properties), std::end(inputSchema.properties), [](auto const& item){return item.first == "includeImage";});
    ASSERT_NE(std::end(inputSchema.properties), find);
    MCP::Data::Property& includeImage = find->second;
    EXPECT_EQ(MCP::Data::PODType::Boolean, includeImage.type);
    EXPECT_EQ("Whether to include an example image", includeImage.description.value_or(""));
    EXPECT_EQ(MCP::Data::PODValue{false}, includeImage.defaultValue.value_or(true));

    EXPECT_FALSE(includeImage.anyOf.has_value());
    EXPECT_FALSE(includeImage.enumNames.has_value());
    EXPECT_FALSE(includeImage.enumValue.has_value());
    EXPECT_FALSE(includeImage.format.has_value());
    EXPECT_FALSE(includeImage.items.has_value());
    EXPECT_FALSE(includeImage.maximum.has_value());
    EXPECT_FALSE(includeImage.minimum.has_value());
    EXPECT_FALSE(includeImage.maxLength.has_value());
    EXPECT_FALSE(includeImage.meta.has_value());
    EXPECT_FALSE(includeImage.oneOf.has_value());
    EXPECT_FALSE(includeImage.optional.has_value());
    EXPECT_FALSE(includeImage.title.has_value());
    EXPECT_FALSE(includeImage.xMCPHeader.has_value());
}

TEST(SchemaTest, ToolGetAnnotatedMessageInputSchema)
{
    MCP::Data::InputSchema inputSchema = MCP::Schema{"https://json-schema.org/draft/2020-12/schema"}
                                            .addProperty(MCP::Zod{"messageType", MCP::Data::PODType::String}
                                                            .description("Type of message to demonstrate different annotation patterns")
                                                            .enumValue({"error", "success", "debug"}))
                                            .addProperty(MCP::Zod{"includeImage", MCP::Data::PODType::Boolean}
                                                            .description("Whether to include an example image")
                                                            .defaultValue(false));

    EXPECT_EQ("https://json-schema.org/draft/2020-12/schema", inputSchema.schema);
    EXPECT_EQ(MCP::Data::PODType::Object, inputSchema.type);
    EXPECT_FALSE(inputSchema.additionalProperties.has_value());
    EXPECT_FALSE(inputSchema.required.has_value());
    EXPECT_TRUE(inputSchema.properties.size() == 2);


    auto find = std::find_if(std::begin(inputSchema.properties), std::end(inputSchema.properties), [](auto const& item){return item.first == "messageType";});
    ASSERT_NE(std::end(inputSchema.properties), find);
    MCP::Data::Property& messageType = find->second;
    EXPECT_EQ(MCP::Data::PODType::String, messageType.type);
    EXPECT_EQ("Type of message to demonstrate different annotation patterns", messageType.description.value_or(""));
    EXPECT_EQ("error", messageType.enumValue.value()[0]);
    EXPECT_EQ("success", messageType.enumValue.value()[1]);
    EXPECT_EQ("debug", messageType.enumValue.value()[2]);

    EXPECT_FALSE(messageType.anyOf.has_value());
    EXPECT_FALSE(messageType.defaultValue.has_value());
    EXPECT_FALSE(messageType.enumNames.has_value());
    EXPECT_FALSE(messageType.format.has_value());
    EXPECT_FALSE(messageType.items.has_value());
    EXPECT_FALSE(messageType.maximum.has_value());
    EXPECT_FALSE(messageType.minimum.has_value());
    EXPECT_FALSE(messageType.maxLength.has_value());
    EXPECT_FALSE(messageType.meta.has_value());
    EXPECT_FALSE(messageType.oneOf.has_value());
    EXPECT_FALSE(messageType.optional.has_value());
    EXPECT_FALSE(messageType.title.has_value());
    EXPECT_FALSE(messageType.xMCPHeader.has_value());


    find = std::find_if(std::begin(inputSchema.properties), std::end(inputSchema.properties), [](auto const& item){return item.first == "includeImage";});
    ASSERT_NE(std::end(inputSchema.properties), find);
    MCP::Data::Property& includeImage = find->second;
    EXPECT_EQ(MCP::Data::PODType::Boolean, includeImage.type);
    EXPECT_EQ("Whether to include an example image", includeImage.description.value_or(""));
    EXPECT_EQ(MCP::Data::PODValue{false}, includeImage.defaultValue.value_or(true));

    EXPECT_FALSE(includeImage.anyOf.has_value());
    EXPECT_FALSE(includeImage.enumNames.has_value());
    EXPECT_FALSE(includeImage.enumValue.has_value());
    EXPECT_FALSE(includeImage.format.has_value());
    EXPECT_FALSE(includeImage.items.has_value());
    EXPECT_FALSE(includeImage.maximum.has_value());
    EXPECT_FALSE(includeImage.minimum.has_value());
    EXPECT_FALSE(includeImage.maxLength.has_value());
    EXPECT_FALSE(includeImage.meta.has_value());
    EXPECT_FALSE(includeImage.oneOf.has_value());
    EXPECT_FALSE(includeImage.optional.has_value());
    EXPECT_FALSE(includeImage.title.has_value());
    EXPECT_FALSE(includeImage.xMCPHeader.has_value());
}
