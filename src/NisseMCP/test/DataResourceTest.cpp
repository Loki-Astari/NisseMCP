#include <gtest/gtest.h>
#include "DataCommon.h"
#include "DataResource.h"
#include "MapPODValue.h"   // nvim-auto-include
#include "ThorSerialize/JsonThor.h"
#include "ThorSerialize/PrinterConfig.h"
#include <sstream>
#include <iterator>
#include <ranges>

using namespace ThorsAnvil::Nisse::MCP;
extern Data::ResultMetaObject  meta;

namespace
{
    Data::RequestMetaObject buildRequestMeta()
    {
        return Data::RequestMetaObject{
                    .progressToken = 101,
                    .protocolVersion = Version::v2024_11_05,
                    .clientInfo = Data::Implementation
                    {
                        .icons = {{
                            Data::Icon{.src = "A", .mimeType = "a/a1", .sizes = {{"1", "2"}}, .theme = Data::Theme::Dark},
                        }},
                        .name = "client1",
                        .title = "The main client",
                        .version = "1.2.3.4",
                        .description = "A client",
                        .websiteUrl = "A web"
                    },
                    .clientCapabilities = {},
                    .logLevel = Data::LoggingLevel::critical
               };
    }
}

TEST(DataResourceTest, ListResourcesRequest)
{
    std::stringstream       output;
    output << ThorsAnvil::Serialize::jsonExporter(
                Data::PaginatedRequestParams{
                                        ._meta = buildRequestMeta(),
                                        .cursor = "Cursor1"
                                    },
                ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    //std::cerr << ">" << output.str() << "<\n";
    EXPECT_EQ(R"({"_meta":{"progressToken":101,"io.modelcontextprotocol/protocolVersion":"2024-11-05","io.modelcontextprotocol/clientInfo":{"icons":[{"src":"A","mimeType":"a/a1","sizes":["1","2"],"theme":"dark"}],"name":"client1","title":"The main client","version":"1.2.3.4","description":"A client","websiteUrl":"A web"},"io.modelcontextprotocol/clientCapabilities":{},"io.modelcontextprotocol/logLevel":"critical"},"cursor":"Cursor1"})", output.str());

    Data::PaginatedRequestParams    result;
    output >> ThorsAnvil::Serialize::jsonImporter(result);

    EXPECT_EQ(Version::v2024_11_05, result._meta.protocolVersion);
    ASSERT_TRUE(result._meta.clientInfo.has_value());
    EXPECT_EQ("client1", result._meta.clientInfo.value().name);
    ASSERT_TRUE(result.cursor.has_value());
    EXPECT_EQ("Cursor1", result.cursor.value());
}

TEST(DataResourceTest, ListResourcesResponse)
{
    Data::Resource          resource1{
                                .icons = {{
                                    Data::Icon{.src = "R", .mimeType = "r/r1", .sizes = {{"1"}}, .theme = Data::Theme::Light}
                                }},
                                .name = "resource1",
                                .title = "Resource One",
                                .uri = "file://resource1",
                                .description = "The first resource",
                                .mimeType = "text/plain",
                                .annotations = {{.audience = {{Data::Role::User}}, .priority = 5, .lastModified = "2026-01-01"}},
                                .size = 1024,
                                ._meta = {}
                            };
    Data::Resource          resource2{.name = "resource2", .uri = "file://resource2"};

    // Note: ListResourcesResult holds references so there is no decode type.
    //       Just validate the output.
    std::stringstream       output;
    output << ThorsAnvil::Serialize::jsonExporter(
                Data::ListResourcesResultOut{
                                        .resources = {std::ref(resource1), std::ref(resource2)},
                                        .resultType = Data::ResultType::Complete,
                                        .nextCursor = "Next1",
                                        .cacheScope = Data::CacheScope::Private,
                                        .ttlMs = 30000,
                                        ._meta = meta,
#if 0
                                        {{
                                            .serverInfo = Data::Implementation{.name = "server1", .version = "4.5.6"}
                                        }}
#endif
                                    },
                ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    //std::cerr << ">" << output.str() << "<\n";
    EXPECT_EQ(R"({"_meta":{"io.modelcontextprotocol/serverInfo":{"name":"server1","version":"4.5.6"}},"resultType":"complete","nextCursor":"Next1","ttlMs":30000,"cacheScope":"private","resources":[{"icons":[{"src":"R","mimeType":"r/r1","sizes":["1"],"theme":"light"}],"name":"resource1","title":"Resource One","uri":"file://resource1","description":"The first resource","mimeType":"text/plain","annotations":{"audience":["user"],"priority":5,"lastModified":"2026-01-01"},"size":1024},{"name":"resource2","uri":"file://resource2"}]})", output.str());
}

TEST(DataResourceTest, ReadResourceRequest)
{
    std::stringstream       output;
    output << ThorsAnvil::Serialize::jsonExporter(
                Data::ReadResourceRequestParams{
                                        ._meta = buildRequestMeta(),
                                        .inputResponses = Data::InputResponses
                                        {
                                            {"form", Data::ElicitResult
                                                     {
                                                        .action = Data::ElicitResultAction::Accept,
                                                        .content = Data::MapPODValue
                                                                   {
                                                                        {"test", "A value"}
                                                                   }
                                                     }
                                            }
                                        },
                                        // {{{"in1", "val1"}}},
                                        .requestState = "State1",
                                        .uri = "file://resource1"
                                    },
                ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    //std::cerr << ">" << output.str() << "<\n";
    EXPECT_EQ(R"({"_meta":{"progressToken":101,"io.modelcontextprotocol/protocolVersion":"2024-11-05","io.modelcontextprotocol/clientInfo":{"icons":[{"src":"A","mimeType":"a/a1","sizes":["1","2"],"theme":"dark"}],"name":"client1","title":"The main client","version":"1.2.3.4","description":"A client","websiteUrl":"A web"},"io.modelcontextprotocol/clientCapabilities":{},"io.modelcontextprotocol/logLevel":"critical"},"inputResponses":{"form":{"action":"accept","content":{"test":"A value"}}},"requestState":"State1","uri":"file://resource1"})", output.str());

    Data::ReadResourceRequestParams result;
    output >> ThorsAnvil::Serialize::jsonImporter(result);

    EXPECT_EQ(Version::v2024_11_05, result._meta.protocolVersion);
    ASSERT_TRUE(result.inputResponses.has_value());
    Data::InputResponses&   input = result.inputResponses.value();
    ASSERT_NE(input.end(), input.find("form"));
    Data::InputResponseRequest& request = input["form"];
    Data::ElicitResult& form = std::get<Data::ElicitResult>(request);
    EXPECT_EQ(Data::ElicitResultAction::Accept, form.action);
    Data::MapPODValue& content = form.content.value();
    ASSERT_NE(content.end(), content.find("test"));
    ASSERT_EQ("A value", content["test"]);
    ASSERT_TRUE(result.requestState.has_value());
    EXPECT_EQ("State1", result.requestState.value());
    EXPECT_EQ("file://resource1", result.uri);
}

TEST(DataResourceTest, ReadResourceResponse)
{
    Data::ResultMetaObject        metaObject{.serverInfo = Data::Implementation{.name = "server1", .version = "4.5.6"} };
    Data::OptCRefResultMetaObject meta{metaObject};
    std::stringstream       output;

    output << ThorsAnvil::Serialize::jsonExporter(
                Data::ReadResourceResultOut{
                                        ._meta = meta,
                                        .resultType = Data::ResultType::Complete,
                                        .ttlMs = 30000,
                                        .cacheScope = Data::CacheScope::Public,
                                        .contents = std::initializer_list<Data::TextBlobResourceContentRange>{
                                            Data::TextBlobResourceContentRange{Data::ResourceContentType::Text, "file://resource1", "text/plain", "Some Text"},
                                            Data::TextBlobResourceContentRange{Data::ResourceContentType::Blob, "file://resource2", "image/png", "SomeBlob"}
                                        }
                                    },
                ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    //std::cerr << ">" << output.str() << "<\n";
    EXPECT_EQ(R"({"_meta":{"io.modelcontextprotocol/serverInfo":{"name":"server1","version":"4.5.6"}},"resultType":"complete","ttlMs":30000,"cacheScope":"public","contents":[{"uri":"file://resource1","mimeType":"text/plain","text":"Some Text"},{"uri":"file://resource2","mimeType":"image/png","blob":"SomeBlob"}]})", output.str());

    Data::ReadResourceResultIn    result;
    output >> ThorsAnvil::Serialize::jsonImporter(result);

    ASSERT_TRUE(result._meta.has_value());
    EXPECT_EQ("server1", result._meta.value().serverInfo.name);
    EXPECT_EQ(Data::ResultType::Complete, result.resultType);
    EXPECT_EQ(30000, result.ttlMs);
    EXPECT_EQ(Data::CacheScope::Public, result.cacheScope);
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

TEST(DataResourceTest, ReadResourceResponseBlobFromStream)
{
    // A pair of istreambuf_iterator is a single pass (input) range.
    // Base64EncodeView only requires an input_range, so the stream is
    // base64 encoded directly without being copied into a string first.
    // Note: istreambuf_iterator (not istream_iterator) so whitespace is not skipped.
    using StreamRange = std::ranges::subrange<std::istreambuf_iterator<char>>;
    static_assert(!std::ranges::forward_range<StreamRange>);

    std::stringstream       input("any carnal pleasure");
    StreamRange             range{std::istreambuf_iterator<char>{input}, std::istreambuf_iterator<char>{}};

    Data::ResultMetaObject        metaObject{.serverInfo = Data::Implementation{.name = "server1", .version = "4.5.6"} };
    Data::OptCRefResultMetaObject meta{metaObject};
    std::stringstream       output;

    output << ThorsAnvil::Serialize::jsonExporter(
                Data::ReadResourceResultOut{
                                        ._meta = meta,
                                        .resultType = Data::ResultType::Complete,
                                        .ttlMs = 30000,
                                        .cacheScope = Data::CacheScope::Public,
                                        .contents = std::initializer_list<Data::TextBlobResourceContentRange>{
                                            // Default mime type for a Blob is "application/octet-stream" which is base64 encoded.
                                            Data::TextBlobResourceContentRange{Data::ResourceContentType::Blob, "file://resource2", range}
                                        }
                                    },
                ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    //std::cerr << ">" << output.str() << "<\n";
    EXPECT_EQ(R"({"_meta":{"io.modelcontextprotocol/serverInfo":{"name":"server1","version":"4.5.6"}},"resultType":"complete","ttlMs":30000,"cacheScope":"public","contents":[{"uri":"file://resource2","mimeType":"application/octet-stream","blob":"YW55IGNhcm5hbCBwbGVhc3VyZQ=="}]})", output.str());
}

TEST(DataResourceTest, ListResourceTemplatesRequest)
{
    std::stringstream       output;
    output << ThorsAnvil::Serialize::jsonExporter(
                Data::PaginatedRequestParams{
                                        ._meta = buildRequestMeta(),
                                        .cursor = {}
                                    },
                ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    //std::cerr << ">" << output.str() << "<\n";
    EXPECT_EQ(R"({"_meta":{"progressToken":101,"io.modelcontextprotocol/protocolVersion":"2024-11-05","io.modelcontextprotocol/clientInfo":{"icons":[{"src":"A","mimeType":"a/a1","sizes":["1","2"],"theme":"dark"}],"name":"client1","title":"The main client","version":"1.2.3.4","description":"A client","websiteUrl":"A web"},"io.modelcontextprotocol/clientCapabilities":{},"io.modelcontextprotocol/logLevel":"critical"}})", output.str());

    Data::PaginatedRequestParams    result;
    output >> ThorsAnvil::Serialize::jsonImporter(result);

    EXPECT_EQ(Version::v2024_11_05, result._meta.protocolVersion);
    EXPECT_FALSE(result.cursor.has_value());
}

TEST(DataResourceTest, ListResourceTemplatesResponse)
{
    std::stringstream       output;
    Data::Resources templates{
                                        {
                                            .icons = {},
                                            .name = "template1",
                                            .title = "Template One",
                                            .uriTemplate = "file://{path}",
                                            .description = "The first template",
                                            .mimeType = "text/plain",
                                            .annotations = {{.audience = {{Data::Role::Assistant}}, .priority = 3, .lastModified = {}}},
                                            ._meta = {}
                                        },
                                        {
                                            .name = "template2",
                                            .uriTemplate = "http://{host}/{path}"
                                        }
                                     };
    Data::RefResources templateHolder;
    templateHolder.emplace_back(templates[0]);
    templateHolder.emplace_back(templates[1]);

    Data::ResultMetaObject    meta = {
                                          .serverInfo = Data::Implementation{.name = "server1", .version = "4.5.6"}
                                     };

    output << ThorsAnvil::Serialize::jsonExporter(
                Data::ListResourceTemplatesResultOut{
                                        .resourceTemplates = templateHolder,
                                        .resultType = Data::ResultType::Complete,
                                        .nextCursor = "Next1",
                                        .cacheScope = Data::CacheScope::Private,
                                        .ttlMs = 30000,
                                        ._meta = meta,
                                    },
                ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    //std::cerr << ">" << output.str() << "<\n";
    EXPECT_EQ(R"({"_meta":{"io.modelcontextprotocol/serverInfo":{"name":"server1","version":"4.5.6"}},"resultType":"complete","nextCursor":"Next1","ttlMs":30000,"cacheScope":"private","resourceTemplates":[{"name":"template1","title":"Template One","uriTemplate":"file://{path}","description":"The first template","mimeType":"text/plain","annotations":{"audience":["assistant"],"priority":3}},{"name":"template2","uriTemplate":"http://{host}/{path}"}]})", output.str());

    Data::ListResourceTemplatesResultIn   result;
    output >> ThorsAnvil::Serialize::jsonImporter(result);

    ASSERT_TRUE(result._meta.has_value());
    EXPECT_EQ("server1", result._meta.value().serverInfo.name);
    EXPECT_EQ(Data::ResultType::Complete, result.resultType);
    ASSERT_TRUE(result.nextCursor.has_value());
    EXPECT_EQ("Next1", result.nextCursor.value());
    EXPECT_EQ(30000, result.ttlMs);
    EXPECT_EQ(Data::CacheScope::Private, result.cacheScope);
    ASSERT_EQ(2, result.resourceTemplates.size());
    EXPECT_EQ("template1", result.resourceTemplates[0].name);
    EXPECT_EQ("file://{path}", result.resourceTemplates[0].uriTemplate);
    ASSERT_TRUE(result.resourceTemplates[0].annotations.has_value());
    ASSERT_TRUE(result.resourceTemplates[0].annotations.value().audience.has_value());
    ASSERT_EQ(1, result.resourceTemplates[0].annotations.value().audience.value().size());
    EXPECT_EQ(Data::Role::Assistant, result.resourceTemplates[0].annotations.value().audience.value()[0]);
    EXPECT_EQ("template2", result.resourceTemplates[1].name);
    EXPECT_EQ("http://{host}/{path}", result.resourceTemplates[1].uriTemplate);
    EXPECT_FALSE(result.resourceTemplates[1].annotations.has_value());
}

TEST(DataResourceTest, ResourceListChangedNotification)
{
    std::stringstream       output;
    output << ThorsAnvil::Serialize::jsonExporter(
                Data::NotificationParams{
                                        ._meta = {{ .subscriptionId = 202 }}
                                    },
                ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    //std::cerr << ">" << output.str() << "<\n";
    EXPECT_EQ(R"({"_meta":{"io.modelcontextprotocol/subscriptionId":202}})", output.str());

    Data::NotificationParams    result;
    output >> ThorsAnvil::Serialize::jsonImporter(result);

    ASSERT_TRUE(result._meta.has_value());
    EXPECT_TRUE(result._meta.value().subscriptionId.has_value());
}

TEST(DataResourceTest, SubscriptionsListenRequest)
{
    std::stringstream       output;
    output << ThorsAnvil::Serialize::jsonExporter(
                Data::SubscriptionsListenRequestParams{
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

    Data::SubscriptionsListenRequestParams  result;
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

TEST(DataResourceTest, SubscriptionsListenResponse)
{
    std::stringstream       output;
    output << ThorsAnvil::Serialize::jsonExporter(
                Data::SubscriptionsListenResult{
                                        .resultType = Data::ResultType::Complete,
                                        ._meta = {
                                            .serverInfo = Data::Implementation{.name = "server1", .version = "4.5.6"},
                                            .subscriptionId = 303
                                        }
                                    },
                ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    //std::cerr << ">" << output.str() << "<\n";
    EXPECT_EQ(R"({"resultType":"complete","_meta":{"io.modelcontextprotocol/serverInfo":{"name":"server1","version":"4.5.6"},"io.modelcontextprotocol/subscriptionId":303}})", output.str());

    Data::SubscriptionsListenResult result;
    output >> ThorsAnvil::Serialize::jsonImporter(result);

    EXPECT_EQ(Data::ResultType::Complete, result.resultType);
    EXPECT_EQ("server1", result._meta.serverInfo.name);
    EXPECT_EQ("4.5.6", result._meta.serverInfo.version);
}
