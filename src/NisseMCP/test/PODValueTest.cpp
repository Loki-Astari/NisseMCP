#include <gtest/gtest.h>
#include "DataTool.h"
#include "ThorSerialize/JsonThor.h"

using namespace ThorsAnvil::Nisse::MCP::Data;

TEST(PODValueTest, PODValueDefault)
{
    PODValue    valuePOD;
    auto&       value = valuePOD.getValue();
    EXPECT_EQ(nullptr, std::get<int*>(value));
}

TEST(PODValueTest, PODValueString)
{
    PODValue    valuePOD("Hi There");
    auto&       value = valuePOD.getValue();
    EXPECT_EQ("Hi There", std::get<std::string>(value));

    valuePOD = "Twist";
    EXPECT_EQ("Twist", std::get<std::string>(value));
}

TEST(PODValueTest, PODValueBool)
{
    PODValue    valuePOD(true);
    auto&       value = valuePOD.getValue();
    EXPECT_EQ(true, std::get<bool>(value));

    valuePOD = false;
    EXPECT_EQ(false, std::get<bool>(value));


}

TEST(PODValueTest, PODValueLong)
{
    PODValue    valuePOD(123L);
    auto&       value = valuePOD.getValue();
    EXPECT_EQ(123, std::get<long>(value));

    valuePOD = 345L;
    EXPECT_EQ(345, std::get<long>(value));
}

TEST(PODValueTest, PODValueDouble)
{
    PODValue    valuePOD(123.5);
    auto&       value = valuePOD.getValue();
    EXPECT_EQ(123.5, std::get<double>(value));

    valuePOD = 345.5;
    EXPECT_EQ(345.5, std::get<double>(value));
}

TEST(PODValueTest, PODValueNull)
{
    PODValue    valuePOD(123.5);
    auto&       value = valuePOD.getValue();
    EXPECT_EQ(123.5, std::get<double>(value));

    valuePOD = nullptr;
    EXPECT_EQ(PODValue{nullptr}, valuePOD);
}

TEST(PODValueTest, PODValueCOPY)
{
    PODValue    valuePOD1(5L);
    PODValue    valuePOD2(valuePOD1);
    auto&       value = valuePOD2.getValue();
    EXPECT_EQ(5, std::get<long>(value));

    valuePOD2 = PODValue("Hi There");
    EXPECT_EQ("Hi There", std::get<std::string>(value));
}

TEST(PODValueTest, DeSerializeLong)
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

TEST(PODValueTest, DeSerializeBool)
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

TEST(PODValueTest, DeSerializeDouble)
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

TEST(PODValueTest, DeSerializeString)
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
TEST(PODValueTest, DeSerializeNull)
{
    PODValue    valuePOD(nullptr);

    std::stringstream out;
    bool test = false;
    if (out << ThorsAnvil::Serialize::jsonExporter(valuePOD)) {
        test = true;
    }
    EXPECT_TRUE(test);
    EXPECT_EQ(R"(null)", out.str());

    std::stringstream   in(R"(null)");
    if (in >> ThorsAnvil::Serialize::jsonImporter(valuePOD)) {
        test = false;
    }
    EXPECT_FALSE(test);
    EXPECT_EQ(PODValue{nullptr}, valuePOD);
}

TEST(PODValueTest, DeSerializeStructure)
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
TEST(PODValueTest, SerializeLong)
{
    PODValue    valuePOD(123L);

    std::stringstream out;
    bool test = false;
    if (out << valuePOD) {
        test = true;
    }
    EXPECT_TRUE(test);

    EXPECT_EQ("123", out.str());
}

TEST(PODValueTest, SerializeBool)
{
    PODValue    valuePOD(true);

    std::stringstream out1;
    bool test = false;
    if (out1 << valuePOD) {
        test = true;
    }
    EXPECT_TRUE(test);
    EXPECT_EQ("1", out1.str());
}

TEST(PODValueTest, SerializeDouble)
{
    PODValue    valuePOD(123.5);

    std::stringstream out;
    bool test = false;
    if (out << valuePOD) {
        test = true;
    }
    EXPECT_TRUE(test);
    EXPECT_EQ("123.5", out.str());
}

TEST(PODValueTest, SerializeString)
{
    PODValue    valuePOD("This is a time to test a string");

    std::stringstream out;
    bool test = false;
    if (out << valuePOD) {
        test = true;
    }
    EXPECT_TRUE(test);
    EXPECT_EQ(R"(This is a time to test a string)", out.str());
}
TEST(PODValueTest, SerializeNull)
{
    PODValue    valuePOD(nullptr);

    std::stringstream out;
    bool test = false;
    if (out << valuePOD) {
        test = true;
    }
    EXPECT_TRUE(test);
    EXPECT_EQ(R"(null)", out.str());
}
TEST(PODValueTest, SerializeArray)
{
    PODValue    valuePOD = PODValue::scanJSON("[1,2,34]");

    std::stringstream out;
    bool test = false;
    if (out << valuePOD) {
        test = true;
    }
    EXPECT_TRUE(test);
    EXPECT_EQ(R"([1,2,34])", out.str());
}
TEST(PODValueTest, SerializeObject)
{
    PODValue    valuePOD = PODValue::scanJSON(R"({"name":"1234","value":"two"})");

    std::stringstream out;
    bool test = false;
    if (out << valuePOD) {
        test = true;
    }
    EXPECT_TRUE(test);
    EXPECT_EQ(R"({"name":"1234","value":"two"})", out.str());
}
