#include <gtest/gtest.h>
#include "JsonCommon.h"
#include "JsonDiscovery.h"
#include "ThorSerialize/JsonThor.h"
#include "ThorSerialize/PrinterConfig.h"
#include <sstream>

using namespace ThorsAnvil::Nisse::MCP;

TEST(JsonDiscoveryTest, DiscoverRequest)
{
    std::stringstream       output;
    output << ThorsAnvil::Serialize::jsonExporter(
                Json::RequestParams{
                                        ._meta =
                                        {
                                            .progressToken = 101,
                                            .protocolVersion = Version::v2024_11_05,
                                            .clientInfo = Json::Implementation
                                            {
                                                .icons =
                                                {{
                                                    Json::Icon{.src = "A", .mimeType = "a/a1", .sizes = {{"1", "2", "3"}}, .theme = Json::Theme::dark},
                                                    Json::Icon{.src = "B", .mimeType = "b/b2", .sizes = {{"4", "5", "6"}}, .theme = Json::Theme::light},
                                                    Json::Icon{.src = "C", .mimeType = "c/c3", .sizes = {{"7", "8", "9"}}, .theme = Json::Theme::light}
                                                }},
                                                .name = "client1",
                                                .title = "The main client",
                                                .version = "1.2.3.4",
                                                .description = "A client",
                                                .websiteUrl = "A web"
                                            },
                                            .clientCapabilities = {},
                                            .logLevel = Json::LoggingLevel::critical
                                        }
                                   },
                ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    // std::cerr << ">" << output.str() << "<\n";
    EXPECT_EQ(R"({"_meta":{"progressToken":101,"io.modelcontextprotocol/protocolVersion":"2024-11-05","io.modelcontextprotocol/clientInfo":{"icons":[{"src":"A","mimeType":"a/a1","sizes":["1","2","3"],"theme":"dark"},{"src":"B","mimeType":"b/b2","sizes":["4","5","6"],"theme":"light"},{"src":"C","mimeType":"c/c3","sizes":["7","8","9"],"theme":"light"}],"name":"client1","title":"The main client","version":"1.2.3.4","description":"A client","websiteUrl":"A web"},"io.modelcontextprotocol/clientCapabilities":{},"io.modelcontextprotocol/logLevel":"critical"}})", output.str());
}


TEST(JsonDiscoveryTest, DiscoverResponse)
{
    std::stringstream       output;
    std::vector<Version>    versions{Version::v2024_11_05, Version::v2025_03_26};
    output << ThorsAnvil::Serialize::jsonExporter(
                Json::DiscoverResult{
                                        .resultType = Json::ResultType::complete,
                                        .supportedVersions = versions,
                                        .capabilities = {
                                            .prompts = {{ .listChanged = true }},
                                            .tools   = {{ .listChanged = true }},
                                            .resources={{ .subscribe = true, .listChanged = true }},
                                        },
                                        ._meta = {{
                                            .serverInfo = Json::Implementation
                                            {
                                                .icons =
                                                {{
                                                    Json::Icon{.src = "A", .mimeType = "a/a1", .sizes = {{"1", "2", "3"}}, .theme = Json::Theme::dark},
                                                    Json::Icon{.src = "B", .mimeType = "b/b2", .sizes = {{"4", "5", "6"}}, .theme = Json::Theme::light},
                                                    Json::Icon{.src = "C", .mimeType = "c/c3", .sizes = {{"7", "8", "9"}}, .theme = Json::Theme::light}
                                                }},
                                                .name = "client1",
                                                .title = "The main client",
                                                .version = "1.2.3.4",
                                                .description = "A client",
                                                .websiteUrl = "A web"
                                            },
                                        }},
                                        .instructions = "Instructions to run",
                                        .ttlMs = 60000,
                                        .cacheScope = Json::CacheScope::Public
                                    },
                ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    //std::cerr << ">" << output.str() << "<\n";
    EXPECT_EQ(R"({"resultType":"complete","supportedVersions":["2024-11-05","2025-03-26"],"capabilities":{"prompts":{"listChanged":true},"tools":{"listChanged":true},"resources":{"subscribe":true,"listChanged":true}},"_meta":{"io.modelcontextprotocol/serverInfo":{"icons":[{"src":"A","mimeType":"a/a1","sizes":["1","2","3"],"theme":"dark"},{"src":"B","mimeType":"b/b2","sizes":["4","5","6"],"theme":"light"},{"src":"C","mimeType":"c/c3","sizes":["7","8","9"],"theme":"light"}],"name":"client1","title":"The main client","version":"1.2.3.4","description":"A client","websiteUrl":"A web"}},"instructions":"Instructions to run","ttlMs":60000,"cacheScope":"public"})", output.str());
}

TEST(JsonDiscoveryTest, DiscoverResponceClient)
{
    // String copied from DiscoverResponse test above
    std::string stream = R"({"resultType":"complete","supportedVersions":["2024-11-05","2025-03-26"],"capabilities":{"prompts":{"listChanged":true},"tools":{"listChanged":true},"resources":{"subscribe":true,"listChanged":true}},"_meta":{"io.modelcontextprotocol/serverInfo":{"icons":[{"src":"A","mimeType":"a/a1","sizes":["1","2","3"],"theme":"dark"},{"src":"B","mimeType":"b/b2","sizes":["4","5","6"],"theme":"light"},{"src":"C","mimeType":"c/c3","sizes":["7","8","9"],"theme":"light"}],"name":"client1","title":"The main client","version":"1.2.3.4","description":"A client","websiteUrl":"A web"}},"instructions":"Instructions to run","ttlMs":60000,"cacheScope":"public"})";
    Json::DiscoverResultDecode  result;
    stream >> ThorsAnvil::Serialize::jsonImporter(result);

    EXPECT_EQ(Json::ResultType::complete, result.resultType);
    ASSERT_EQ(2, result.supportedVersions.size());
    EXPECT_EQ(Version::v2024_11_05, result.supportedVersions[0]);
    EXPECT_EQ(Version::v2025_03_26, result.supportedVersions[1]);
    ASSERT_TRUE(result.capabilities.prompts.has_value());
    ASSERT_TRUE(result.capabilities.prompts.value().listChanged.has_value());
    EXPECT_TRUE(result.capabilities.prompts.value().listChanged.value());
    ASSERT_TRUE(result.capabilities.tools.has_value());
    ASSERT_TRUE(result.capabilities.tools.value().listChanged.has_value());
    EXPECT_TRUE(result.capabilities.tools.value().listChanged.value());
    ASSERT_TRUE(result.capabilities.resources.has_value());
    ASSERT_TRUE(result.capabilities.resources.value().listChanged.has_value());
    EXPECT_TRUE(result.capabilities.resources.value().listChanged.value());
    ASSERT_TRUE(result.capabilities.resources.value().subscribe.has_value());
    EXPECT_TRUE(result.capabilities.resources.value().subscribe.value());
    ASSERT_TRUE(result._meta.has_value());
    ASSERT_TRUE(result._meta.value().serverInfo.icons.has_value());
    ASSERT_EQ(3, result._meta.value().serverInfo.icons.value().size());
    EXPECT_EQ("A", result._meta.value().serverInfo.icons.value()[0].src);
    EXPECT_EQ("a/a1", result._meta.value().serverInfo.icons.value()[0].mimeType);
    EXPECT_EQ(Json::Theme::dark, result._meta.value().serverInfo.icons.value()[0].theme);
    ASSERT_TRUE(result._meta.value().serverInfo.icons.value()[0].sizes.has_value());
    ASSERT_EQ(3, result._meta.value().serverInfo.icons.value()[0].sizes.value().size());
    EXPECT_EQ("1", result._meta.value().serverInfo.icons.value()[0].sizes.value()[0]);
    EXPECT_EQ("2", result._meta.value().serverInfo.icons.value()[0].sizes.value()[1]);
    EXPECT_EQ("3", result._meta.value().serverInfo.icons.value()[0].sizes.value()[2]);
    EXPECT_EQ("B", result._meta.value().serverInfo.icons.value()[1].src);
    EXPECT_EQ("b/b2", result._meta.value().serverInfo.icons.value()[1].mimeType);
    EXPECT_EQ(Json::Theme::light, result._meta.value().serverInfo.icons.value()[1].theme);
    ASSERT_TRUE(result._meta.value().serverInfo.icons.value()[1].sizes.has_value());
    ASSERT_EQ(3, result._meta.value().serverInfo.icons.value()[1].sizes.value().size());
    EXPECT_EQ("4", result._meta.value().serverInfo.icons.value()[1].sizes.value()[0]);
    EXPECT_EQ("5", result._meta.value().serverInfo.icons.value()[1].sizes.value()[1]);
    EXPECT_EQ("6", result._meta.value().serverInfo.icons.value()[1].sizes.value()[2]);
    EXPECT_EQ("C", result._meta.value().serverInfo.icons.value()[2].src);
    EXPECT_EQ("c/c3", result._meta.value().serverInfo.icons.value()[2].mimeType);
    EXPECT_EQ(Json::Theme::light, result._meta.value().serverInfo.icons.value()[2].theme);
    ASSERT_TRUE(result._meta.value().serverInfo.icons.value()[2].sizes.has_value());
    ASSERT_EQ(3, result._meta.value().serverInfo.icons.value()[2].sizes.value().size());
    EXPECT_EQ("7", result._meta.value().serverInfo.icons.value()[2].sizes.value()[0]);
    EXPECT_EQ("8", result._meta.value().serverInfo.icons.value()[2].sizes.value()[1]);
    EXPECT_EQ("9", result._meta.value().serverInfo.icons.value()[2].sizes.value()[2]);
    EXPECT_EQ("client1", result._meta.value().serverInfo.name);
    ASSERT_TRUE(result._meta.value().serverInfo.title.has_value());
    EXPECT_EQ("The main client", result._meta.value().serverInfo.title.value());
    EXPECT_EQ("1.2.3.4", result._meta.value().serverInfo.version);
    ASSERT_TRUE(result._meta.value().serverInfo.description.has_value());
    EXPECT_EQ("A client", result._meta.value().serverInfo.description.value());
    ASSERT_TRUE(result._meta.value().serverInfo.websiteUrl.has_value());
    EXPECT_EQ("A web", result._meta.value().serverInfo.websiteUrl.value());
    ASSERT_TRUE(result.instructions.has_value());
    EXPECT_EQ("Instructions to run", result.instructions.value());
    EXPECT_EQ(60000, result.ttlMs);
    EXPECT_EQ(Json::CacheScope::Public, result.cacheScope);
}
