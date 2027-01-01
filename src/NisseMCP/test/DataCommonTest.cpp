#include <gtest/gtest.h>
#include "DataCommon.h"

using namespace ThorsAnvil::Nisse::MCP;

TEST(DataCommonTest, ResultTypeComplete)
{
    std::string  out;
    out << ThorsAnvil::Serialize::jsonExporter(Data::ResultType::Complete);

    EXPECT_EQ(R"("complete")", out);
}
TEST(DataCommonTest, ResultTypeInputRequired)
{
    std::string  out;
    out << ThorsAnvil::Serialize::jsonExporter(Data::ResultType::Input_required);

    EXPECT_EQ(R"("input_required")", out);
}

TEST(DataCommonTest, CacheScopePublic)
{
    std::string  out;
    out << ThorsAnvil::Serialize::jsonExporter(Data::CacheScope::Public);

    EXPECT_EQ(R"("public")", out);
}
TEST(DataCommonTest, CacheScopePrivate)
{
    std::string  out;
    out << ThorsAnvil::Serialize::jsonExporter(Data::CacheScope::Private);

    EXPECT_EQ(R"("private")", out);
}

TEST(DataCommonTest, RoleUser)
{
    std::string  out;
    out << ThorsAnvil::Serialize::jsonExporter(Data::Role::User);

    EXPECT_EQ(R"("user")", out);
}
TEST(DataCommonTest, RoleAssistant)
{
    std::string  out;
    out << ThorsAnvil::Serialize::jsonExporter(Data::Role::Assistant);

    EXPECT_EQ(R"("assistant")", out);
}

TEST(DataCommonTest, ThemeLight)
{
    std::string  out;
    out << ThorsAnvil::Serialize::jsonExporter(Data::Theme::Light);

    EXPECT_EQ(R"("light")", out);
}
TEST(DataCommonTest, ThemeDark)
{
    std::string  out;
    out << ThorsAnvil::Serialize::jsonExporter(Data::Theme::Dark);

    EXPECT_EQ(R"("dark")", out);
}

TEST(DataCommonTest, LoggingLevelDebug)
{
    std::string  out;
    out << ThorsAnvil::Serialize::jsonExporter(Data::LoggingLevel::Debug);

    EXPECT_EQ(R"("debug")", out);
}
TEST(DataCommonTest, LoggingLevelInfo)
{
    std::string  out;
    out << ThorsAnvil::Serialize::jsonExporter(Data::LoggingLevel::Info);

    EXPECT_EQ(R"("info")", out);
}
TEST(DataCommonTest, LoggingLevelNotice)
{
    std::string  out;
    out << ThorsAnvil::Serialize::jsonExporter(Data::LoggingLevel::Notice);

    EXPECT_EQ(R"("notice")", out);
}
TEST(DataCommonTest, LoggingLevelWarning)
{
    std::string  out;
    out << ThorsAnvil::Serialize::jsonExporter(Data::LoggingLevel::Warning);

    EXPECT_EQ(R"("warning")", out);
}
TEST(DataCommonTest, LoggingLevelError)
{
    std::string  out;
    out << ThorsAnvil::Serialize::jsonExporter(Data::LoggingLevel::Error);

    EXPECT_EQ(R"("error")", out);
}
TEST(DataCommonTest, LoggingLevelAlert)
{
    std::string  out;
    out << ThorsAnvil::Serialize::jsonExporter(Data::LoggingLevel::Alert);

    EXPECT_EQ(R"("alert")", out);
}
TEST(DataCommonTest, LoggingLevelEmergency)
{
    std::string  out;
    out << ThorsAnvil::Serialize::jsonExporter(Data::LoggingLevel::Emergency);

    EXPECT_EQ(R"("emergency")", out);
}
