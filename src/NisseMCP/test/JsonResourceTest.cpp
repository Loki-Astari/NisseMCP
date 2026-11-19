#include <gtest/gtest.h>
#include "JsonCommon.h"
#include "JsonResource.h"
#include "ThorSerialize/JsonThor.h"
#include "ThorSerialize/PrinterConfig.h"
#include <sstream>

using namespace ThorsAnvil::Nisse::MCP;

namespace
{
    Json::RequestMetaObject buildRequestMeta()
    {
        return Json::RequestMetaObject{
                    .progressToken = 101,
                    .protocolVersion = Version::v2024_11_05,
                    .clientInfo = Json::Implementation
                    {
                        .icons = {{
                            Json::Icon{.src = "A", .mimeType = "a/a1", .sizes = {{"1", "2"}}, .theme = Json::Theme::dark},
                        }},
                        .name = "client1",
                        .title = "The main client",
                        .version = "1.2.3.4",
                        .description = "A client",
                        .websiteUrl = "A web"
                    },
                    .clientCapabilities = {},
                    .logLevel = Json::LoggingLevel::critical
               };
    }
}

TEST(JsonResourceTest, ListResourcesRequest)
{
    std::stringstream       output;
    output << ThorsAnvil::Serialize::jsonExporter(
                Json::PaginatedRequestParams{
                                        ._meta = buildRequestMeta(),
                                        .cursor = "Cursor1"
                                    },
                ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    //std::cerr << ">" << output.str() << "<\n";
    EXPECT_EQ(R"({"_meta":{"progressToken":101,"io.modelcontextprotocol/protocolVersion":"2024-11-05","io.modelcontextprotocol/clientInfo":{"icons":[{"src":"A","mimeType":"a/a1","sizes":["1","2"],"theme":"dark"}],"name":"client1","title":"The main client","version":"1.2.3.4","description":"A client","websiteUrl":"A web"},"io.modelcontextprotocol/clientCapabilities":{},"io.modelcontextprotocol/logLevel":"critical"},"cursor":"Cursor1"})", output.str());

    Json::PaginatedRequestParams    result;
    output >> ThorsAnvil::Serialize::jsonImporter(result);

    EXPECT_EQ(Version::v2024_11_05, result._meta.protocolVersion);
    ASSERT_TRUE(result._meta.clientInfo.has_value());
    EXPECT_EQ("client1", result._meta.clientInfo.value().name);
    ASSERT_TRUE(result.cursor.has_value());
    EXPECT_EQ("Cursor1", result.cursor.value());
}

TEST(JsonResourceTest, ListResourcesResponse)
{
    Json::Resource          resource1{
                                .icons = {{
                                    Json::Icon{.src = "R", .mimeType = "r/r1", .sizes = {{"1"}}, .theme = Json::Theme::light}
                                }},
                                .name = "resource1",
                                .title = "Resource One",
                                .uri = "file://resource1",
                                .description = "The first resource",
                                .mimeType = "text/plain",
                                .annotations = {{.audience = {{Json::Role::user}}, .priority = 5, .lastModified = "2026-01-01"}},
                                .size = 1024,
                                ._meta = {}
                            };
    Json::Resource          resource2{.name = "resource2", .uri = "file://resource2"};

    // Note: ListResourcesResult holds references so there is no decode type.
    //       Just validate the output.
    std::stringstream       output;
    output << ThorsAnvil::Serialize::jsonExporter(
                Json::ListResourcesResult{
                                        .resources = {std::ref(resource1), std::ref(resource2)},
                                        .resultType = Json::ResultType::complete,
                                        .nextCursor = "Next1",
                                        .cacheScope = Json::CacheScope::Private,
                                        .ttlMs = 30000,
                                        ._meta = {{
                                            .serverInfo = Json::Implementation{.name = "server1", .version = "4.5.6"}
                                        }}
                                    },
                ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    //std::cerr << ">" << output.str() << "<\n";
    EXPECT_EQ(R"({"_meta":{"io.modelcontextprotocol/serverInfo":{"name":"server1","version":"4.5.6"}},"resultType":"complete","nextCursor":"Next1","ttlMs":30000,"cacheScope":"private","resources":[{"icons":[{"src":"R","mimeType":"r/r1","sizes":["1"],"theme":"light"}],"name":"resource1","title":"Resource One","uri":"file://resource1","description":"The first resource","mimeType":"text/plain","annotations":{"audience":["user"],"priority":5,"lastModified":"2026-01-01"},"size":1024},{"name":"resource2","uri":"file://resource2"}]})", output.str());
}

TEST(JsonResourceTest, ReadResourceRequest)
{
    std::stringstream       output;
    output << ThorsAnvil::Serialize::jsonExporter(
                Json::ReadResourceRequestParams{
                                        ._meta = buildRequestMeta(),
                                        .inputResponses = {{{"in1", "val1"}}},
                                        .requestState = "State1",
                                        .uri = "file://resource1"
                                    },
                ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    //std::cerr << ">" << output.str() << "<\n";
    EXPECT_EQ(R"({"_meta":{"progressToken":101,"io.modelcontextprotocol/protocolVersion":"2024-11-05","io.modelcontextprotocol/clientInfo":{"icons":[{"src":"A","mimeType":"a/a1","sizes":["1","2"],"theme":"dark"}],"name":"client1","title":"The main client","version":"1.2.3.4","description":"A client","websiteUrl":"A web"},"io.modelcontextprotocol/clientCapabilities":{},"io.modelcontextprotocol/logLevel":"critical"},"inputResponses":{"in1":"val1"},"requestState":"State1","uri":"file://resource1"})", output.str());

    Json::ReadResourceRequestParams result;
    output >> ThorsAnvil::Serialize::jsonImporter(result);

    EXPECT_EQ(Version::v2024_11_05, result._meta.protocolVersion);
    ASSERT_TRUE(result.inputResponses.has_value());
    EXPECT_EQ("val1", result.inputResponses.value()["in1"]);
    ASSERT_TRUE(result.requestState.has_value());
    EXPECT_EQ("State1", result.requestState.value());
    EXPECT_EQ("file://resource1", result.uri);
}

TEST(JsonResourceTest, ReadResourceResponse)
{
    std::stringstream       output;
    output << ThorsAnvil::Serialize::jsonExporter(
                Json::ReadResourceResult{
                                        ._meta = {{
                                            .serverInfo = Json::Implementation{.name = "server1", .version = "4.5.6"}
                                        }},
                                        .resultType = Json::ResultType::complete,
                                        .ttlMs = 30000,
                                        .cacheScope = Json::CacheScope::Public,
                                        .contents = {
                                            Json::TextBlobResourceContent{.uri = "file://resource1", .mimeType = "text/plain", .text = "Some Text"},
                                            Json::TextBlobResourceContent{.uri = "file://resource2", .mimeType = "image/png", .blob = "SomeBlob"}
                                        }
                                    },
                ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    //std::cerr << ">" << output.str() << "<\n";
    EXPECT_EQ(R"({"_meta":{"io.modelcontextprotocol/serverInfo":{"name":"server1","version":"4.5.6"}},"resultType":"complete","ttlMs":30000,"cacheScope":"public","contents":[{"uri":"file://resource1","mimeType":"text/plain","text":"Some Text"},{"uri":"file://resource2","mimeType":"image/png","blob":"SomeBlob"}]})", output.str());

    Json::ReadResourceResult    result;
    output >> ThorsAnvil::Serialize::jsonImporter(result);

    ASSERT_TRUE(result._meta.has_value());
    EXPECT_EQ("server1", result._meta.value().serverInfo.name);
    EXPECT_EQ(Json::ResultType::complete, result.resultType);
    EXPECT_EQ(30000, result.ttlMs);
    EXPECT_EQ(Json::CacheScope::Public, result.cacheScope);
    ASSERT_EQ(2, result.contents.size());
    EXPECT_EQ("file://resource1", result.contents[0].uri);
    ASSERT_TRUE(result.contents[0].text.has_value());
    EXPECT_EQ("Some Text", result.contents[0].text.value());
    EXPECT_FALSE(result.contents[0].blob.has_value());
    EXPECT_EQ("file://resource2", result.contents[1].uri);
    EXPECT_FALSE(result.contents[1].text.has_value());
    ASSERT_TRUE(result.contents[1].blob.has_value());
    EXPECT_EQ("SomeBlob", result.contents[1].blob.value());
}

TEST(JsonResourceTest, ListResourceTemplatesRequest)
{
    std::stringstream       output;
    output << ThorsAnvil::Serialize::jsonExporter(
                Json::PaginatedRequestParams{
                                        ._meta = buildRequestMeta(),
                                        .cursor = {}
                                    },
                ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    //std::cerr << ">" << output.str() << "<\n";
    EXPECT_EQ(R"({"_meta":{"progressToken":101,"io.modelcontextprotocol/protocolVersion":"2024-11-05","io.modelcontextprotocol/clientInfo":{"icons":[{"src":"A","mimeType":"a/a1","sizes":["1","2"],"theme":"dark"}],"name":"client1","title":"The main client","version":"1.2.3.4","description":"A client","websiteUrl":"A web"},"io.modelcontextprotocol/clientCapabilities":{},"io.modelcontextprotocol/logLevel":"critical"}})", output.str());

    Json::PaginatedRequestParams    result;
    output >> ThorsAnvil::Serialize::jsonImporter(result);

    EXPECT_EQ(Version::v2024_11_05, result._meta.protocolVersion);
    EXPECT_FALSE(result.cursor.has_value());
}

TEST(JsonResourceTest, ListResourceTemplatesResponse)
{
    std::stringstream       output;
    Json::Resources templates{
                                        {
                                            .icons = {},
                                            .name = "template1",
                                            .title = "Template One",
                                            .uriTemplate = "file://{path}",
                                            .description = "The first template",
                                            .mimeType = "text/plain",
                                            .annotations = {{.audience = {{Json::Role::assistant}}, .priority = 3, .lastModified = {}}},
                                            ._meta = {}
                                        },
                                        {
                                            .name = "template2",
                                            .uriTemplate = "http://{host}/{path}"
                                        }
                                     };
    Json::RefResources templateHolder;
    templateHolder.emplace_back(templates[0]);
    templateHolder.emplace_back(templates[1]);

    output << ThorsAnvil::Serialize::jsonExporter(
                Json::ListResourceTemplatesResult{
                                        .resourceTemplates = templateHolder,
                                        .resultType = Json::ResultType::complete,
                                        .nextCursor = "Next1",
                                        .cacheScope = Json::CacheScope::Private,
                                        .ttlMs = 30000,
                                        ._meta = {{
                                            .serverInfo = Json::Implementation{.name = "server1", .version = "4.5.6"}
                                        }},
                                    },
                ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    //std::cerr << ">" << output.str() << "<\n";
    EXPECT_EQ(R"({"_meta":{"io.modelcontextprotocol/serverInfo":{"name":"server1","version":"4.5.6"}},"resultType":"complete","nextCursor":"Next1","ttlMs":30000,"cacheScope":"private","resourceTemplates":[{"name":"template1","title":"Template One","uriTemplate":"file://{path}","description":"The first template","mimeType":"text/plain","annotations":{"audience":["assistant"],"priority":3}},{"name":"template2","uriTemplate":"http://{host}/{path}"}]})", output.str());

    Json::ListResourceTemplatesResultDecode   result;
    output >> ThorsAnvil::Serialize::jsonImporter(result);

    ASSERT_TRUE(result._meta.has_value());
    EXPECT_EQ("server1", result._meta.value().serverInfo.name);
    EXPECT_EQ(Json::ResultType::complete, result.resultType);
    ASSERT_TRUE(result.nextCursor.has_value());
    EXPECT_EQ("Next1", result.nextCursor.value());
    EXPECT_EQ(30000, result.ttlMs);
    EXPECT_EQ(Json::CacheScope::Private, result.cacheScope);
    ASSERT_EQ(2, result.resourceTemplates.size());
    EXPECT_EQ("template1", result.resourceTemplates[0].name);
    EXPECT_EQ("file://{path}", result.resourceTemplates[0].uriTemplate);
    ASSERT_TRUE(result.resourceTemplates[0].annotations.has_value());
    ASSERT_TRUE(result.resourceTemplates[0].annotations.value().audience.has_value());
    ASSERT_EQ(1, result.resourceTemplates[0].annotations.value().audience.value().size());
    EXPECT_EQ(Json::Role::assistant, result.resourceTemplates[0].annotations.value().audience.value()[0]);
    EXPECT_EQ("template2", result.resourceTemplates[1].name);
    EXPECT_EQ("http://{host}/{path}", result.resourceTemplates[1].uriTemplate);
    EXPECT_FALSE(result.resourceTemplates[1].annotations.has_value());
}

TEST(JsonResourceTest, ResourceListChangedNotification)
{
    std::stringstream       output;
    output << ThorsAnvil::Serialize::jsonExporter(
                Json::NotificationParams{
                                        ._meta = {{ .subscriptionId = 202 }}
                                    },
                ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    //std::cerr << ">" << output.str() << "<\n";
    EXPECT_EQ(R"({"_meta":{"io.modelcontextprotocol/subscriptionId":202}})", output.str());

    Json::NotificationParams    result;
    output >> ThorsAnvil::Serialize::jsonImporter(result);

    ASSERT_TRUE(result._meta.has_value());
    EXPECT_TRUE(result._meta.value().subscriptionId.has_value());
}

TEST(JsonResourceTest, SubscriptionsListenRequest)
{
    std::stringstream       output;
    output << ThorsAnvil::Serialize::jsonExporter(
                Json::SubscriptionsListenRequestParams{
                                        ._meta = buildRequestMeta(),
                                        .notifications = {
                                            .toolsListChanged = true,
                                            .promptsListChanged = false,
                                            .resourcesListChanged = true,
                                            .resourceSubscriptions = {{"file://resource1", "file://resource2"}}
                                        }
                                    },
                ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    //std::cerr << ">" << output.str() << "<\n";
    EXPECT_EQ(R"({"_meta":{"progressToken":101,"io.modelcontextprotocol/protocolVersion":"2024-11-05","io.modelcontextprotocol/clientInfo":{"icons":[{"src":"A","mimeType":"a/a1","sizes":["1","2"],"theme":"dark"}],"name":"client1","title":"The main client","version":"1.2.3.4","description":"A client","websiteUrl":"A web"},"io.modelcontextprotocol/clientCapabilities":{},"io.modelcontextprotocol/logLevel":"critical"},"notifications":{"toolsListChanged":true,"promptsListChanged":false,"resourcesListChanged":true,"resourceSubscriptions":["file://resource1","file://resource2"]}})", output.str());

    Json::SubscriptionsListenRequestParams  result;
    output >> ThorsAnvil::Serialize::jsonImporter(result);

    EXPECT_EQ(Version::v2024_11_05, result._meta.protocolVersion);
    ASSERT_TRUE(result.notifications.toolsListChanged.has_value());
    EXPECT_TRUE(result.notifications.toolsListChanged.value());
    ASSERT_TRUE(result.notifications.promptsListChanged.has_value());
    EXPECT_FALSE(result.notifications.promptsListChanged.value());
    ASSERT_TRUE(result.notifications.resourcesListChanged.has_value());
    EXPECT_TRUE(result.notifications.resourcesListChanged.value());
    ASSERT_TRUE(result.notifications.resourceSubscriptions.has_value());
    ASSERT_EQ(2, result.notifications.resourceSubscriptions.value().size());
    EXPECT_EQ("file://resource1", result.notifications.resourceSubscriptions.value()[0]);
    EXPECT_EQ("file://resource2", result.notifications.resourceSubscriptions.value()[1]);
}

TEST(JsonResourceTest, SubscriptionsListenResponse)
{
    std::stringstream       output;
    output << ThorsAnvil::Serialize::jsonExporter(
                Json::SubscriptionsListenResult{
                                        .resultType = Json::ResultType::complete,
                                        ._meta = {
                                            .serverInfo = Json::Implementation{.name = "server1", .version = "4.5.6"},
                                            .subscriptionId = 303
                                        }
                                    },
                ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    //std::cerr << ">" << output.str() << "<\n";
    EXPECT_EQ(R"({"resultType":"complete","_meta":{"io.modelcontextprotocol/serverInfo":{"name":"server1","version":"4.5.6"},"io.modelcontextprotocol/subscriptionId":303}})", output.str());

    Json::SubscriptionsListenResult result;
    output >> ThorsAnvil::Serialize::jsonImporter(result);

    EXPECT_EQ(Json::ResultType::complete, result.resultType);
    EXPECT_EQ("server1", result._meta.serverInfo.name);
    EXPECT_EQ("4.5.6", result._meta.serverInfo.version);
}
