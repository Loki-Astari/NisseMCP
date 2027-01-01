#include <gtest/gtest.h>
#include "DataCommon.h"
#include "DataContent.h"   // nvim-auto-include
#include "DataPrompt.h"
#include "MapPODValue.h"   // nvim-auto-include
#include "ThorSerialize/JsonThor.h"
#include "ThorSerialize/PrinterConfig.h"
#include <sstream>

using namespace ThorsAnvil::Nisse::MCP;
Data::ResultMetaObject  meta{.serverInfo = Data::Implementation{.name = "server1", .version = "4.5.6"}};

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
                    .logLevel = Data::LoggingLevel::Critical
               };
    }
}

TEST(DataPrompTest, PromptListRequest)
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

    ASSERT_TRUE(result._meta.progressToken.has_value());
    EXPECT_EQ(Version::v2024_11_05, result._meta.protocolVersion);
    ASSERT_TRUE(result._meta.clientInfo.has_value());
    EXPECT_EQ("client1", result._meta.clientInfo.value().name);
    ASSERT_TRUE(result._meta.logLevel.has_value());
    EXPECT_EQ(Data::LoggingLevel::Critical, result._meta.logLevel.value());
    ASSERT_TRUE(result.cursor.has_value());
    EXPECT_EQ("Cursor1", result.cursor.value());
}

TEST(DataPrompTest, PromptListResponse)
{
    Data::Prompt            prompt1{
                                .name = "prompt1",
                                .title = "Prompt One",
                                .description = "The first prompt",
                                .icons = {{
                                    Data::Icon{.src = "P", .mimeType = "p/p1", .sizes = {{"1"}}, .theme = Data::Theme::Light}
                                }},
                                .arguments = {{
                                    Data::PromptArgument{.name = "arg1", .title = "Arg One", .description = "First arg", .required = true},
                                    Data::PromptArgument{.name = "arg2", .title = {}, .description = {}, .required = false}
                                }},
                                ._meta = {}
                            };
    Data::Prompt            prompt2{.name = "prompt2"};

    std::stringstream       output;
    output << ThorsAnvil::Serialize::jsonExporter(
                Data::ListPromptsResultOut{
                                        .prompts = {std::ref(prompt1), std::ref(prompt2)},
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
    EXPECT_EQ(R"({"_meta":{"io.modelcontextprotocol/serverInfo":{"name":"server1","version":"4.5.6"}},"resultType":"complete","prompts":[{"name":"prompt1","title":"Prompt One","description":"The first prompt","icons":[{"src":"P","mimeType":"p/p1","sizes":["1"],"theme":"light"}],"arguments":[{"name":"arg1","title":"Arg One","description":"First arg","required":true},{"name":"arg2","required":false}]},{"name":"prompt2"}],"nextCursor":"Next1","ttlMs":30000,"cacheScope":"private"})", output.str());

    Data::ListPromptsResultIn   result;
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
    EXPECT_EQ(Data::ResultType::Complete, result.resultType);
    ASSERT_TRUE(result.nextCursor.has_value());
    EXPECT_EQ("Next1", result.nextCursor.value());
    EXPECT_EQ(Data::CacheScope::Private, result.cacheScope);
    EXPECT_EQ(30000, result.ttlMs);
    ASSERT_TRUE(result._meta.has_value());
    EXPECT_EQ("server1", result._meta.value().serverInfo.name);
    EXPECT_EQ("4.5.6", result._meta.value().serverInfo.version);
}

TEST(DataPrompTest, PromptGetRequest)
{
    std::stringstream       output;
    output << ThorsAnvil::Serialize::jsonExporter(
                Data::GetPromptRequestParams{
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
                                        .name = "prompt1",
                                        .arguments = {{{"arg1", "argVal1"}, {"arg2", "argVal2"}}}
                                    },
                ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    //std::cerr << ">" << output.str() << "<\n";
    EXPECT_EQ(R"({"_meta":{"progressToken":101,"io.modelcontextprotocol/protocolVersion":"2024-11-05","io.modelcontextprotocol/clientInfo":{"icons":[{"src":"A","mimeType":"a/a1","sizes":["1","2"],"theme":"dark"}],"name":"client1","title":"The main client","version":"1.2.3.4","description":"A client","websiteUrl":"A web"},"io.modelcontextprotocol/clientCapabilities":{},"io.modelcontextprotocol/logLevel":"critical"},"inputResponses":{"form":{"action":"accept","content":{"test":"A value"}}},"requestState":"State1","name":"prompt1","arguments":{"arg1":"argVal1","arg2":"argVal2"}})", output.str());

    Data::GetPromptRequestParams    result;
    output >> ThorsAnvil::Serialize::jsonImporter(result);

    EXPECT_EQ(Version::v2024_11_05, result._meta.protocolVersion);
    ASSERT_TRUE(result.inputResponses.has_value());
    Data::InputResponses&       response = result.inputResponses.value();
    ASSERT_NE(response.end(), result.inputResponses.value().find("form"));
    Data::InputResponseRequest& resp = result.inputResponses.value()["form"];
    Data::ElicitResult& form = std::get<Data::ElicitResult>(resp);
    EXPECT_EQ(Data::ElicitResultAction::Accept, form.action);
    //ASSERT_NE(form.content.end(), form.content.find("test"));
    EXPECT_EQ("A value", form.content.value()["test"]);
    ASSERT_TRUE(result.requestState.has_value());
    EXPECT_EQ("State1", result.requestState.value());
    EXPECT_EQ("prompt1", result.name);
    ASSERT_TRUE(result.arguments.has_value());
    ASSERT_EQ(2, result.arguments.value().size());
    EXPECT_EQ("argVal1", result.arguments.value()["arg1"]);
    EXPECT_EQ("argVal2", result.arguments.value()["arg2"]);
}

TEST(DataPrompTest, PromptGetResponse)
{
    std::stringstream               output;
    Data::ResultMetaObject          meta{.serverInfo = Data::Implementation{.name = "server1", .version = "4.5.6"}};
    Data::OptCRefResultMetaObject   metaOptRef{meta};
    output << ThorsAnvil::Serialize::jsonExporter(
                Data::GetPromptResultOut{
                                        ._meta =  metaOptRef,
                                        .resultType = Data::ResultType::Complete,
                                        .description = "A prompt result",
                                        .messages = std::initializer_list<Data::PromptMessage>{
                                            Data::PromptMessage{.role = Data::Role::User,      .content = Data::TextContent{.text = "Hello"}},
                                            Data::PromptMessage{.role = Data::Role::Assistant, .content = Data::ImageContent{.data = "ImgData", .mimeType = "image/png"}},
                                            Data::PromptMessage{.role = Data::Role::User,      .content = Data::AudioContent{.data = "AudData", .mimeType = "audio/wav"}},
                                            Data::PromptMessage{.role = Data::Role::Assistant, .content = Data::ResourceLink{.name = "link1", .uri = "file://link1"}},
                                            Data::PromptMessage{.role = Data::Role::User,      .content = Data::EmbeddedResource{.resource = {Data::ResourceContentType::Text, "file://res1", "Resource Text"}}}
                                        }
                                    },
                ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    //std::cerr << ">" << output.str() << "<\n";
    EXPECT_EQ(R"({"_meta":{"io.modelcontextprotocol/serverInfo":{"name":"server1","version":"4.5.6"}},"resultType":"complete","description":"A prompt result","messages":[{"role":"user","content":{"type":"text","text":"Hello"}},{"role":"assistant","content":{"type":"image","data":"ImgData","mimeType":"image/png"}},{"role":"user","content":{"type":"audio","data":"AudData","mimeType":"audio/wav"}},{"role":"assistant","content":{"type":"resource_link","name":"link1","uri":"file://link1"}},{"role":"user","content":{"type":"resource","resource":{"uri":"file://res1","mimeType":"text/plain","text":"Resource Text"}}}]})", output.str());

    Data::GetPromptResultIn  result;
    output >> ThorsAnvil::Serialize::jsonImporter(result);

    ASSERT_TRUE(result._meta.has_value());
    EXPECT_EQ("server1", result._meta.value().serverInfo.name);
    EXPECT_EQ(Data::ResultType::Complete, result.resultType);
    ASSERT_TRUE(result.description.has_value());
    EXPECT_EQ("A prompt result", result.description.value());
    ASSERT_EQ(5, result.messages.size());

    EXPECT_EQ(Data::Role::User, result.messages[0].role);
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(result.messages[0].content));
    EXPECT_EQ("Hello", std::get<Data::TextContent>(result.messages[0].content).text);

    EXPECT_EQ(Data::Role::Assistant, result.messages[1].role);
    ASSERT_TRUE(std::holds_alternative<Data::ImageContent>(result.messages[1].content));
    EXPECT_EQ("ImgData", std::get<Data::ImageContent>(result.messages[1].content).data);
    EXPECT_EQ("image/png", std::get<Data::ImageContent>(result.messages[1].content).mimeType);

    ASSERT_TRUE(std::holds_alternative<Data::AudioContent>(result.messages[2].content));
    EXPECT_EQ("AudData", std::get<Data::AudioContent>(result.messages[2].content).data);
    EXPECT_EQ("audio/wav", std::get<Data::AudioContent>(result.messages[2].content).mimeType);

    ASSERT_TRUE(std::holds_alternative<Data::ResourceLink>(result.messages[3].content));
    EXPECT_EQ("link1", std::get<Data::ResourceLink>(result.messages[3].content).name);
    EXPECT_EQ("file://link1", std::get<Data::ResourceLink>(result.messages[3].content).uri);

    ASSERT_TRUE(std::holds_alternative<Data::EmbeddedResource>(result.messages[4].content));
    EXPECT_EQ("file://res1", std::get<Data::EmbeddedResource>(result.messages[4].content).resource.uri);
    ASSERT_TRUE(std::get<Data::EmbeddedResource>(result.messages[4].content).resource.text.has_value());
    EXPECT_EQ("Resource Text", std::get<Data::EmbeddedResource>(result.messages[4].content).resource.text.value());
}

TEST(DataPrompTest, PromptListChangedNotification)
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
