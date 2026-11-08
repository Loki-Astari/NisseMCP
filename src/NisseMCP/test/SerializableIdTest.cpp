#include <gtest/gtest.h>
#include <sstream>
#include "SerializableId.h"
#include "ThorSerialize/JsonThor.h"

using namespace ThorsAnvil::Nisse::MCP;

TEST(SerializableIdTest, LongSerialize)
{
    SerializableId      id{1234};

    std::stringstream   output;
    output << ThorsAnvil::Serialize::jsonExporter(id);

    EXPECT_EQ("1234", output.str());
}

TEST(SerializableIdTest, StringSerialize)
{
    SerializableId      id{"ID:1234"};

    std::stringstream   output;
    output << ThorsAnvil::Serialize::jsonExporter(id);

    EXPECT_EQ(R"("ID:1234")", output.str());
}

TEST(SerializableIdTest, LongDeSerialize)
{
    SerializableId      id;

    std::stringstream   input{"1234"};
    input >> ThorsAnvil::Serialize::jsonImporter(id);

    ASSERT_TRUE(std::holds_alternative<long>(id));
    EXPECT_EQ(1234, std::get<long>(id));
}

TEST(SerializableIdTest, StringDeSerialize)
{
    SerializableId      id;

    std::stringstream   input{R"("ID:1234")"};
    input >> ThorsAnvil::Serialize::jsonImporter(id);

    ASSERT_TRUE(std::holds_alternative<std::string>(id));
    EXPECT_EQ("ID:1234", std::get<std::string>(id));
}

