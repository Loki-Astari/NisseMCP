#include <gtest/gtest.h>
#include "JsonCommon.h"
#include "JsonPrompt.h"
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

TEST(JsonPrompTest, PromptListRequest)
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

    ASSERT_TRUE(result._meta.progressToken.has_value());
    EXPECT_EQ(Version::v2024_11_05, result._meta.protocolVersion);
    ASSERT_TRUE(result._meta.clientInfo.has_value());
    EXPECT_EQ("client1", result._meta.clientInfo.value().name);
    ASSERT_TRUE(result._meta.logLevel.has_value());
    EXPECT_EQ(Json::LoggingLevel::critical, result._meta.logLevel.value());
    ASSERT_TRUE(result.cursor.has_value());
    EXPECT_EQ("Cursor1", result.cursor.value());
}

TEST(JsonPrompTest, PromptListResponse)
{
    Json::Prompt            prompt1{
                                .name = "prompt1",
                                .title = "Prompt One",
                                .description = "The first prompt",
                                .icons = {{
                                    Json::Icon{.src = "P", .mimeType = "p/p1", .sizes = {{"1"}}, .theme = Json::Theme::light}
                                }},
                                .arguments = {{
                                    Json::PromptArgument{.name = "arg1", .title = "Arg One", .description = "First arg", .required = true},
                                    Json::PromptArgument{.name = "arg2", .title = {}, .description = {}, .required = false}
                                }},
                                ._meta = {}
                            };
    Json::Prompt            prompt2{.name = "prompt2"};

    std::stringstream       output;
    output << ThorsAnvil::Serialize::jsonExporter(
                Json::ListPromptsResult{
                                        .prompts = {std::ref(prompt1), std::ref(prompt2)},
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
    EXPECT_EQ(R"({"_meta":{"io.modelcontextprotocol/serverInfo":{"name":"server1","version":"4.5.6"}},"resultType":"complete","prompts":[{"name":"prompt1","title":"Prompt One","description":"The first prompt","icons":[{"src":"P","mimeType":"p/p1","sizes":["1"],"theme":"light"}],"arguments":[{"name":"arg1","title":"Arg One","description":"First arg","required":true},{"name":"arg2","required":false}]},{"name":"prompt2"}],"nextCursor":"Next1","ttlMs":30000,"cacheScope":"private"})", output.str());

    Json::ListPromptsResultDecode   result;
    output >> ThorsAnvil::Serialize::jsonImporter(result);

    ASSERT_EQ(2, result.prompts.size());
    EXPECT_EQ("prompt1", result.prompts[0].name);
    ASSERT_TRUE(result.prompts[0].title.has_value());
    EXPECT_EQ("Prompt One", result.prompts[0].title.value());
    ASSERT_TRUE(result.prompts[0].arguments.has_value());
    ASSERT_EQ(2, result.prompts[0].arguments.value().size());
    EXPECT_EQ("arg1", result.prompts[0].arguments.value()[0].name);
    ASSERT_TRUE(result.prompts[0].arguments.value()[0].required.has_value());
    EXPECT_TRUE(result.prompts[0].arguments.value()[0].required.value());
    EXPECT_EQ("arg2", result.prompts[0].arguments.value()[1].name);
    EXPECT_EQ("prompt2", result.prompts[1].name);
    EXPECT_FALSE(result.prompts[1].title.has_value());
    EXPECT_EQ(Json::ResultType::complete, result.resultType);
    ASSERT_TRUE(result.nextCursor.has_value());
    EXPECT_EQ("Next1", result.nextCursor.value());
    EXPECT_EQ(Json::CacheScope::Private, result.cacheScope);
    EXPECT_EQ(30000, result.ttlMs);
    ASSERT_TRUE(result._meta.has_value());
    EXPECT_EQ("server1", result._meta.value().serverInfo.name);
    EXPECT_EQ("4.5.6", result._meta.value().serverInfo.version);
}

TEST(JsonPrompTest, PromptGetRequest)
{
    std::stringstream       output;
    output << ThorsAnvil::Serialize::jsonExporter(
                Json::GetPromptRequestParams{
                                        ._meta = buildRequestMeta(),
                                        .inputResponses = {{{"in1", "val1"}}},
                                        .requestState = "State1",
                                        .name = "prompt1",
                                        .arguments = {{{"arg1", "argVal1"}, {"arg2", "argVal2"}}}
                                    },
                ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    //std::cerr << ">" << output.str() << "<\n";
    EXPECT_EQ(R"({"_meta":{"progressToken":101,"io.modelcontextprotocol/protocolVersion":"2024-11-05","io.modelcontextprotocol/clientInfo":{"icons":[{"src":"A","mimeType":"a/a1","sizes":["1","2"],"theme":"dark"}],"name":"client1","title":"The main client","version":"1.2.3.4","description":"A client","websiteUrl":"A web"},"io.modelcontextprotocol/clientCapabilities":{},"io.modelcontextprotocol/logLevel":"critical"},"inputResponses":{"in1":"val1"},"requestState":"State1","name":"prompt1","arguments":{"arg1":"argVal1","arg2":"argVal2"}})", output.str());

    Json::GetPromptRequestParams    result;
    output >> ThorsAnvil::Serialize::jsonImporter(result);

    EXPECT_EQ(Version::v2024_11_05, result._meta.protocolVersion);
    ASSERT_TRUE(result.inputResponses.has_value());
    EXPECT_EQ("val1", result.inputResponses.value()["in1"]);
    ASSERT_TRUE(result.requestState.has_value());
    EXPECT_EQ("State1", result.requestState.value());
    EXPECT_EQ("prompt1", result.name);
    ASSERT_TRUE(result.arguments.has_value());
    ASSERT_EQ(2, result.arguments.value().size());
    EXPECT_EQ("argVal1", result.arguments.value()["arg1"]);
    EXPECT_EQ("argVal2", result.arguments.value()["arg2"]);
}

TEST(JsonPrompTest, PromptGetResponse)
{
    std::stringstream       output;
    output << ThorsAnvil::Serialize::jsonExporter(
                Json::GetPromptResult{
                                        ._meta = {{
                                            .serverInfo = Json::Implementation{.name = "server1", .version = "4.5.6"}
                                        }},
                                        .resultType = Json::ResultType::complete,
                                        .description = "A prompt result",
                                        .messages = {
                                            Json::PromptMessage{.role = Json::Role::user,      .content = Json::TextContent{.text = "Hello"}},
                                            Json::PromptMessage{.role = Json::Role::assistant, .content = Json::ImageContent{.data = "ImgData", .mimeType = "image/png"}},
                                            Json::PromptMessage{.role = Json::Role::user,      .content = Json::AudioContent{.data = "AudData", .mimeType = "audio/wav"}},
                                            Json::PromptMessage{.role = Json::Role::assistant, .content = Json::ResourceLink{.name = "link1", .uri = "file://link1"}},
                                            Json::PromptMessage{.role = Json::Role::user,      .content = Json::EmbeddedResource{.resource = {.uri = "file://res1", .text = "Resource Text"}}}
                                        }
                                    },
                ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    //std::cerr << ">" << output.str() << "<\n";
    EXPECT_EQ(R"({"_meta":{"io.modelcontextprotocol/serverInfo":{"name":"server1","version":"4.5.6"}},"resultType":"complete","description":"A prompt result","messages":[{"role":"user","content":{"type":"text","text":"Hello"}},{"role":"assistant","content":{"type":"image","data":"ImgData","mimeType":"image/png"}},{"role":"user","content":{"type":"audio","data":"AudData","mimeType":"audio/wav"}},{"role":"assistant","content":{"type":"resource_link","name":"link1","uri":"file://link1"}},{"role":"user","content":{"type":"resource","resource":{"uri":"file://res1","text":"Resource Text"}}}]})", output.str());

    Json::GetPromptResult   result;
    output >> ThorsAnvil::Serialize::jsonImporter(result);

    ASSERT_TRUE(result._meta.has_value());
    EXPECT_EQ("server1", result._meta.value().serverInfo.name);
    EXPECT_EQ(Json::ResultType::complete, result.resultType);
    ASSERT_TRUE(result.description.has_value());
    EXPECT_EQ("A prompt result", result.description.value());
    ASSERT_EQ(5, result.messages.size());

    EXPECT_EQ(Json::Role::user, result.messages[0].role);
    ASSERT_TRUE(std::holds_alternative<Json::TextContent>(result.messages[0].content));
    EXPECT_EQ("Hello", std::get<Json::TextContent>(result.messages[0].content).text);

    EXPECT_EQ(Json::Role::assistant, result.messages[1].role);
    ASSERT_TRUE(std::holds_alternative<Json::ImageContent>(result.messages[1].content));
    EXPECT_EQ("ImgData", std::get<Json::ImageContent>(result.messages[1].content).data);
    EXPECT_EQ("image/png", std::get<Json::ImageContent>(result.messages[1].content).mimeType);

    ASSERT_TRUE(std::holds_alternative<Json::AudioContent>(result.messages[2].content));
    EXPECT_EQ("AudData", std::get<Json::AudioContent>(result.messages[2].content).data);
    EXPECT_EQ("audio/wav", std::get<Json::AudioContent>(result.messages[2].content).mimeType);

    ASSERT_TRUE(std::holds_alternative<Json::ResourceLink>(result.messages[3].content));
    EXPECT_EQ("link1", std::get<Json::ResourceLink>(result.messages[3].content).name);
    EXPECT_EQ("file://link1", std::get<Json::ResourceLink>(result.messages[3].content).uri);

    ASSERT_TRUE(std::holds_alternative<Json::EmbeddedResource>(result.messages[4].content));
    EXPECT_EQ("file://res1", std::get<Json::EmbeddedResource>(result.messages[4].content).resource.uri);
    ASSERT_TRUE(std::get<Json::EmbeddedResource>(result.messages[4].content).resource.text.has_value());
    EXPECT_EQ("Resource Text", std::get<Json::EmbeddedResource>(result.messages[4].content).resource.text.value());
}

TEST(JsonPrompTest, PromptListChangedNotification)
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
