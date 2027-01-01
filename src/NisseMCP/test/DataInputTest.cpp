#include <gtest/gtest.h>
#include "DataInput.h"

using namespace ThorsAnvil::Nisse::MCP;

TEST(DataInputTest, ElicitModeForm)
{
    std::string output;
    output << ThorsAnvil::Serialize::jsonExporter(Data::ElicitMode::Form);

    EXPECT_EQ(R"("form")", output);
}

TEST(DataInputTest, ElicitModeURL)
{
    std::string output;
    output << ThorsAnvil::Serialize::jsonExporter(Data::ElicitMode::Url);

    EXPECT_EQ(R"("url")", output);
}
