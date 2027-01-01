#include <gtest/gtest.h>
#include "DataCompletion.h"
#include "ThorSerialize/JsonThor.h"
#include "ThorSerialize/Traits.h"
#include "ThorSerialize/SerUtil.h"
#include <ranges>


using namespace ThorsAnvil::Nisse::MCP::Data;

std::vector<std::string_view>    result{"Martin","Mark","Ken","Stephen","David","Don"};

TEST(DataCompletionTest, Vector)
{
    std::string ss;

    ss << ThorsAnvil::Serialize::jsonExporter(
            CompleteResultOut
            {
                .resultType = ResultType::Complete,
                .completion =
                {
                    .values = result
                }
            });
    std::cerr << ">" << ss << "<\n";
    auto find = ss.find(R"(["Martin", "Mark", "Ken", "Stephen", "David", "Don"])");
    EXPECT_NE(std::string::npos, find);
}

TEST(DataCompletionTest, Filter)
{
    std::string ss;

    ss << ThorsAnvil::Serialize::jsonExporter(
            CompleteResultOut
            {
                .resultType = ResultType::Complete,
                .completion =
                {
                    .values = result | std::views::filter([](std::string_view const& item){return item.starts_with("Ma");})
                }
            });
    auto find = ss.find(R"(["Martin", "Mark"])");
    EXPECT_NE(std::string::npos, find);
}
