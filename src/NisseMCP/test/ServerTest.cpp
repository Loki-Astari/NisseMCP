#include <gtest/gtest.h>
#include "Common.h"
#include "DataCommon.h"
#include "DataContent.h"
#include "DataResource.h"
#include "PODValue.h"
#include "Server.h"
#include "JsonRPC.h"
#include "ActionDiscovery.h"
#include "ActionPrompt.h"
#include "ActionTool.h"
#include "ActionResource.h"
#include "Schema.h"

#include "ThorSerialize/JsonThor.h"
#include "ThorSerialize/SerUtil.h"
#include "ThorSerialize/PrinterConfig.h"
#include "ThorSerialize/Traits.h"

#include <iostream>
#include <thread>
#include <sstream>
#include <variant>

using namespace ThorsAnvil::Nisse::MCP;

TEST(ServerTest, Construct)
{
    std::stringstream   in;
    std::stringstream   out;
    Transport           transport{in, out};
    Server              server{ServerConfigBuilder{}
                                    .name("test")
                                    .version("1.0")
                                    .build(),
                               transport
                              };
}

ThorsAnvil::Serialize::PrinterConfig  streamConfig{ThorsAnvil::Serialize::OutputType::Stream};

TEST(ServerTest, DiscoverySimpleInput)
{
    using Test     = Action::DiscoverRequest;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    std::stringstream   in;
    in << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{1, Test::method(), Request{}}, streamConfig) << "\n";

    std::stringstream   out;
    Transport           transport{in, out};
    Server              server{ServerConfigBuilder{}
                                    .name("test")
                                    .version("1.0")
                                    .instructions("we want to test")
                                    .build(),
                                transport
                              };
    server.run();

    // Get the JsonRPC output.
    JsonRPCInput responseRPC;
    bool ok = false;
    if (out.str() >> ThorsAnvil::Serialize::jsonImporter(responseRPC)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

    ASSERT_EQ("2.0", responseRPC.jsonrpc);
    ASSERT_TRUE(responseRPC.id.has_value());
    ASSERT_TRUE(std::holds_alternative<long>(responseRPC.id.value()));
    ASSERT_EQ(1, std::get<long>(responseRPC.id.value()));
    ASSERT_FALSE(responseRPC.error.has_value());
    ASSERT_FALSE(responseRPC.method.has_value());
    ASSERT_FALSE(responseRPC.params.has_value());
    ASSERT_TRUE(responseRPC.result.has_value());

    Response    response;
    ok = false;
    if (responseRPC.result.value().getView() >> ThorsAnvil::Serialize::jsonImporter(response)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

    EXPECT_EQ(1, response.supportedVersions.size());
    EXPECT_EQ(Version::v2026_07_28, response.supportedVersions[0]);

    ASSERT_TRUE(response._meta.has_value());
    ASSERT_EQ("test", response._meta.value().serverInfo.name);
    ASSERT_EQ("1.0", response._meta.value().serverInfo.version);
    ASSERT_EQ("we want to test", response.instructions);

    EXPECT_FALSE(response.capabilities.prompts.has_value());
    EXPECT_FALSE(response.capabilities.tools.has_value());
    EXPECT_FALSE(response.capabilities.resources.has_value());
}

template<typename Test, typename Response = Test::ClientResponse, typename Request = Test::Request>
class ServerTester
{
    std::function<void(Server&)> init;
    bool valid;
    public:
        ServerTester(std::function<void(Server&)>&& init)
            : init{std::move(init)}
            , valid{false}
        {}
        Response getServerResponse(Request const& request)
        {
            Response response;
            getServerResponseDo(request, response);
            return response;
        }
        Response getServerError(Request const& request)
        {
            Response response;
            getServerErrorDo(request, response);
            return response;
        }
    private:
        void getServerResponseDo(Request const& request, Response& response)
        {
            std::stringstream   in;
            in << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{1, Test::method(), request}, streamConfig) << "\n";

            std::stringstream   out;
            Transport           transport{in, out};
            Server              server{ServerConfigBuilder{}
                                            .name("test")
                                            .version("1.0")
                                            .instructions("we want to test")
                                            .addSupportedVersion(Version::v2025_03_26)
                                            .addSupportedVersion(Version::v2025_11_25)
                                            .build(),
                                       transport
                                      };
            init(server);
            server.run();

            std::size_t count = std::ranges::count(out.str(), '\n');
            ASSERT_EQ(1, count);

            // Get the JsonRPC output.
            JsonRPCInput responseRPC;
            bool ok = false;
            if (out.str() >> ThorsAnvil::Serialize::jsonImporter(responseRPC)) {
                ok = true;
            }
            ASSERT_TRUE(ok);

            ASSERT_TRUE(responseRPC.result.has_value());

            ok = false;
            if (responseRPC.result.value().getView() >> ThorsAnvil::Serialize::jsonImporter(response)) {
                ok = true;
            }
            ASSERT_TRUE(ok);

            valid = true;
        }
        void getServerErrorDo(Request const& request, Response& response)
        {
            std::stringstream   in;
            in << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{1, Test::method(), request}, streamConfig) << "\n";

            std::stringstream   out;
            Transport           transport{in, out};
            Server              server{ServerConfigBuilder{}
                                            .name("test")
                                            .version("1.0")
                                            .instructions("we want to test")
                                            .addSupportedVersion(Version::v2025_03_26)
                                            .addSupportedVersion(Version::v2025_11_25)
                                            .build(),
                                       transport
                                      };
            init(server);
            server.run();

            std::size_t count = std::ranges::count(out.str(), '\n');
            ASSERT_EQ(1, count);

            // Get the JsonRPC output.
            JsonRPCInput responseRPC;
            bool ok = false;
            if (out.str() >> ThorsAnvil::Serialize::jsonImporter(responseRPC)) {
                ok = true;
            }
            ASSERT_TRUE(ok);

            ASSERT_FALSE(responseRPC.result.has_value());
            ASSERT_TRUE(responseRPC.error.has_value());

            ok = false;
            if (responseRPC.error.value().getView() >> ThorsAnvil::Serialize::jsonImporter(response)) {
                ok = true;
            }
            ASSERT_TRUE(ok);

            valid = true;
        }
    public:
        bool isValid() const {return valid;}
};

TEST(ServerTest, DiscoveryMultipleSupportedVersions)
{
    using Test     = Action::DiscoverRequest;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    ServerTester<Test>  server([](Server&){});
    Response response = server.getServerResponse(Request{});
    ASSERT_TRUE(server.isValid());

    ASSERT_EQ(2, response.supportedVersions.size());
    EXPECT_EQ(Version::v2025_11_25, response.supportedVersions[0]);
    EXPECT_EQ(Version::v2025_03_26, response.supportedVersions[1]);
}

struct TestPrompt: ServerType::Prompt
{
    public:
        TestPrompt()
        {
            name = "TestPrompt";
        }
        virtual void execute(ServerType::PromptActionTransport& transport, Data::ArgumentValues const& arguments, Data::InputResponses const&) const override
        {
            auto shouldThrow = arguments.find("Throw");
            if (shouldThrow != arguments.end()) {
                throw std::runtime_error("Fail");
            }
            transport.sendResponse(std::initializer_list<Data::PromptMessage>{{Data::Role::User, {}}, {Data::Role::User, {}}});
        }
        virtual bool hasCompletion() const override {return true;}
        virtual void complete(Data::PromptReference const&, Data::CompleteRequestParams&, ServerType::CompletionActionTransport& transport) override
        {
            using namespace std::string_literals;
            transport.sendResponse({"Prompt-Value1"s, "Prompt-Value2"s, "Prompt-Value3"s});
        }
};
TEST(ServerTest, DiscoveryWithPrompt)
{
    using Test     = Action::DiscoverRequest;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    TestPrompt          prompt;
    ServerTester<Test>  server([&](Server& server)
    {
        server.addPrompt(prompt);
    });
    Response response = server.getServerResponse(Request{});
    ASSERT_TRUE(server.isValid());

    EXPECT_TRUE(response.capabilities.prompts.has_value());
}
struct TestResource: ServerType::Resource
{
    public:
        TestResource(): ServerType::Resource{"test://resource"} {}
        virtual void getResource(ServerType::ResourceActionTransport& resourceTransport, MapString const& val, Data::InputResponses const& input) const override
        {
            auto find = input.find("Throw");
            if (find != input.end()) {
                throw std::runtime_error("Resource Throw");
            }
            resourceTransport.sendResponse(std::initializer_list<Data::TextBlobResourceContentRange>{
                    Data::TextBlobResourceContentRange{Data::ResourceContentType::Text, "test://resource", "R1"},
                    Data::TextBlobResourceContentRange{Data::ResourceContentType::Blob, "test://resource#blob", "B1"},
            });
        }
};
struct TestResourceTemplate: ServerType::Resource
{
    public:
        TestResourceTemplate(): ServerType::Resource{"test://template/{Bob}/fork"} {}
        virtual void getResource(ServerType::ResourceActionTransport& resourceTransport, MapString const& val, Data::InputResponses const& /*input*/) const override
        {
            using namespace std::string_literals;
            auto find = val.find("Bob");
            std::string const& bob = find == std::end(val) ? "<Not Found>"s : find->second;
            resourceTransport.sendResponse(std::initializer_list<Data::TextBlobResourceContentRange>{
                    Data::TextBlobResourceContentRange{Data::ResourceContentType::Text, "test://template", std::format("R1 >{}<", bob)},
                    Data::TextBlobResourceContentRange{Data::ResourceContentType::Blob, "test://template#blob", std::format("B1 >{}<", bob)},
            });
        }
        virtual bool hasCompletion() const override {return true;}
        virtual void complete(Data::ResourceTemplateReference const&, Data::CompleteRequestParams&, ServerType::CompletionActionTransport& transport) override
        {
            using namespace std::string_literals;
            transport.sendResponse({"Resource-Value1"s, "Resource-Value2"s, "Resource-Value3"s});
        }
};
TEST(ServerTest, DiscoveryWithResource)
{
    using Test     = Action::DiscoverRequest;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    TestResource        resource;
    ServerTester<Test>  server([&](Server& server)
    {
        server.addResource(resource);
    });
    Response response = server.getServerResponse(Request{});
    ASSERT_TRUE(server.isValid());

    EXPECT_TRUE(response.capabilities.resources.has_value());
}

TEST(ServerTest, DiscoveryWithResourceTemplate)
{
    using Test     = Action::DiscoverRequest;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    TestResourceTemplate resource;
    ServerTester<Test>  server([&](Server& server)
    {
        server.addResource(resource);
    });
    Response response = server.getServerResponse(Request{});
    ASSERT_TRUE(server.isValid());

    EXPECT_TRUE(response.capabilities.resources.has_value());
}

TEST(ServerTest, CompletionFromResource)
{
    using Test     = Action::CompletionComplete;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    TestResourceTemplate        resource;
    ServerTester<Test>  server([&](Server& server)
    {
        server.addResource(resource);
    });
    Response response = server.getServerResponse(Request{{}, Data::ResourceTemplateReference{.uri = "test://template/{Bob}/fork"}, {}, {}});
    ASSERT_TRUE(server.isValid());

    using namespace std::string_literals;
    EXPECT_EQ(Data::ResultType::Complete, response.resultType);
    ASSERT_EQ(3, response.completion.values.size());
    EXPECT_EQ("Resource-Value1"s, response.completion.values[0]);
    EXPECT_EQ("Resource-Value2"s, response.completion.values[1]);
    EXPECT_EQ("Resource-Value3"s, response.completion.values[2]);
    EXPECT_EQ(false, response.completion.hasMore.has_value());
}
TEST(ServerTest, CompletionFromPrompt)
{
    using Test     = Action::CompletionComplete;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    TestPrompt        prompt;
    ServerTester<Test>  server([&](Server& server)
    {
        server.addPrompt(prompt);
    });
    Response response = server.getServerResponse(Request{{}, Data::PromptReference{.name = "TestPrompt"}, {}, {}});
    ASSERT_TRUE(server.isValid());

    using namespace std::string_literals;
    EXPECT_EQ(Data::ResultType::Complete, response.resultType);
    ASSERT_EQ(3, response.completion.values.size());
    EXPECT_EQ("Prompt-Value1"s, response.completion.values[0]);
    EXPECT_EQ("Prompt-Value2"s, response.completion.values[1]);
    EXPECT_EQ("Prompt-Value3"s, response.completion.values[2]);
    EXPECT_EQ(false, response.completion.hasMore.has_value());
}

struct TestTool: ServerType::Tool
{
    public:
        TestTool()
        {
            name = "TestTool";
            inputSchema = Schema{"schema://A"}
                            .allowAdditionalProperties(false)
                            .addProperty(Zod{"ThrowServer" , Data::PODType::Integer})
                            .addProperty(Zod{"Throw" , Data::PODType::Integer})
                            .addProperty(Zod{"PropString", Data::PODType::String}.isRequired())
                            .addProperty(Zod{"PropInteger", Data::PODType::Integer}.defaultValue(42L).minimum(4).maximum(100))
                            .addProperty(Zod{"PropNumber", Data::PODType::Number}.minimum(5).maximum(255))
                            .addProperty(Zod{"PropBool"}.anyOf({Data::PODType::Boolean, Data::PODType::Null}))
                            .addProperty(Zod{"PropNull", Data::PODType::Null})
                            .addProperty(Zod{"PropArray", Data::PODType::Array})
                            .addProperty(Zod{"PropObject", Data::PODType::Object})
                            .addProperty(Zod{"Traffic", Data::PODType::String}.enumValue({"Red", "Amber", "Green"}))
                            .addProperty(Zod{"Small", Data::PODType::String}.maxLength(3))
                            .addProperty(Zod{"URI", Data::PODType::String}.format(Data::StringFormat::Uri));
        }
        virtual void call(ServerType::ServerToolTransport& toolTransport, Data::MapPODValue const& values, Data::InputResponses const& /*input*/) override
        {
            auto find1 = values.find("ThrowServer");
            if (find1 != values.end()) {
                throw ErrorOut<LogInfoInternal>{-32, "Bob", LogInfoInternal{"tim", "bad work"}};
            }
            auto find2 = values.find("Throw");
            if (find2 != values.end()) {
                throw std::runtime_error("Exception from Call");
            }
            std::vector<Data::ContentBlock> content;
            for (auto const& v: values) {
                switch (v.second.getType())
                {
                    case Data::PODType::String:     content.emplace_back(Data::TextContent{.text = std::format("Prop: {}  Type: String   Value: {}", v.first, v.second.getData<std::string>() )});  break;
                    case Data::PODType::Boolean:    content.emplace_back(Data::TextContent{.text = std::format("Prop: {}  Type: Bool     Value: {}", v.first, v.second.getData<bool>())});          break;
                    case Data::PODType::Integer:    content.emplace_back(Data::TextContent{.text = std::format("Prop: {}  Type: Int      Value: {}", v.first, v.second.getData<long>())});          break;
                    case Data::PODType::Number:     content.emplace_back(Data::TextContent{.text = std::format("Prop: {}  Type: Number   Value: {}", v.first, v.second.getData<double>())});        break;
                    case Data::PODType::Array:      content.emplace_back(Data::TextContent{.text = std::format("Prop: {}  Type: Array    Value: {}", v.first, v.second.getData<JSONObject>().getView())}); break;
                    case Data::PODType::Object:     content.emplace_back(Data::TextContent{.text = std::format("Prop: {}  Type: Object   Value: {}", v.first, v.second.getData<JSONObject>().getView())}); break;
                    case Data::PODType::Null:       content.emplace_back(Data::TextContent{.text = std::format("Prop: {}  Type: Null     Value: null", v.first)});                                  break;
                }
            }
            toolTransport.sendResponse(content);
        }
};
TEST(ServerTest, DiscoveryWithTool)
{
    using Test     = Action::DiscoverRequest;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    TestTool            tool;
    ServerTester<Test>  server([&](Server& server)
    {
        server.addTool(tool);
    });
    Response response = server.getServerResponse(Request{});
    ASSERT_TRUE(server.isValid());

    EXPECT_TRUE(response.capabilities.tools.has_value());
}

TEST(ServerTest, PromptList)
{
    using Test     = Action::PromptList;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    TestPrompt          prompt;
    ServerTester<Test>  server([&](Server& server)
    {
        server.addPrompt(prompt);
        server.addPrompt(prompt);
        server.addPrompt(prompt);
        server.addPrompt(prompt);
    });
    Response response = server.getServerResponse(Request{});
    ASSERT_TRUE(server.isValid());

    EXPECT_EQ(4, response.prompts.size());
}
TEST(ServerTest, ResourceList)
{
    using Test     = Action::ResourceList;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    TestResource        resource;
    ServerTester<Test>  server([&](Server& server)
    {
        server.addResource(resource);
        server.addResource(resource);
        server.addResource(resource);
    });
    Response response = server.getServerResponse(Request{});
    ASSERT_TRUE(server.isValid());

    EXPECT_EQ(3, response.resources.size());
}

TEST(ServerTest, ResourceTemplateList)
{
    using Test     = Action::ResourceTemplatesList;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    TestResourceTemplate resource;
    ServerTester<Test>  server([&](Server& server)
    {
        server.addResource(resource);
        server.addResource(resource);
        server.addResource(resource);
    });
    Response response = server.getServerResponse(Request{});
    ASSERT_TRUE(server.isValid());

    EXPECT_EQ(3, response.resourceTemplates.size());
}

TEST(ServerTest, ToolList)
{
    using Test     = Action::ToolList;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    TestTool            tool;
    ServerTester<Test>  server([&](Server& server)
    {
        server.addTool(tool);
        server.addTool(tool);
        server.addTool(tool);
        server.addTool(tool);
        server.addTool(tool);
    });
    Response response  = server.getServerResponse(Request{});
    ASSERT_TRUE(server.isValid());

    EXPECT_EQ(5, response.tools.size());
}

TEST(ServerTest, PromptGet)
{
    using Test     = Action::PromptGet;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    TestPrompt          prompt;
    ServerTester<Test, Response>  server([&](Server& server)
    {
        server.addPrompt(prompt);
    });
    Response response = server.getServerResponse(Request{.name = "TestPrompt"});
    ASSERT_TRUE(server.isValid());

    EXPECT_EQ(2, response.messages.size());
}

TEST(ServerTest, PromptGetThrows)
{
    using Test     = Action::PromptGet;
    using Request  = Test::Request;
    using Response = ErrorIn<LogInfoRead>;

    TestPrompt          prompt;
    ServerTester<Test, Response>  server([&](Server& server)
    {
        server.addPrompt(prompt);
    });
    Response response = server.getServerError(Request{.name = "TestPrompt", .arguments = Data::ArgumentValues{{"Throw","Do"}}});
    std::cerr << ThorsAnvil::Serialize::jsonExporter(response) << "\n\n";
    EXPECT_EQ(-32603, response.code);
    EXPECT_EQ("Internal error", response.message);
}

TEST(ServerTest, PromptGetNoSuchPrompt)
{
    using Test     = Action::PromptGet;
    using Request  = Test::Request;

    TestPrompt          prompt;
    ServerTester<Test, ErrorIn<>>  server([&](Server& server)
    {
        server.addPrompt(prompt);
    });
    ErrorIn response = server.getServerError(Request{.name = "BadPrompt"});
    ASSERT_TRUE(server.isValid());

    EXPECT_EQ(response.code, -32602);
}

TEST(ServerTest, ResourceRead)
{
    using Test     = Action::ResourceRead;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    TestResource        resource;
    ServerTester<Test, Response>  server([&](Server& server)
    {
        server.addResource(resource);
    });
    Response response = server.getServerResponse(Request{.uri = "test://resource"});
    ASSERT_TRUE(server.isValid());

    ASSERT_EQ(2, response.contents.size());
    EXPECT_EQ("text/plain", response.contents[0].mimeType);
    ASSERT_TRUE(response.contents[0].text.has_value());
    ASSERT_FALSE(response.contents[0].blob.has_value());
    EXPECT_EQ("R1", response.contents[0].text.value());

    EXPECT_EQ("application/octet-stream", response.contents[1].mimeType);
    ASSERT_FALSE(response.contents[1].text.has_value());
    ASSERT_TRUE(response.contents[1].blob.has_value());
    EXPECT_EQ("QjE=", response.contents[1].blob.value());
}

TEST(ServerTest, ResourceReadThrows)
{
    using Test     = Action::ResourceRead;
    using Request  = Test::Request;
    using Response = ErrorIn<LogInfoRead>;
    //using Response = Test::ClientResponse;

    TestResource        resource;
    ServerTester<Test, Response>  server([&](Server& server)
    {
        server.addResource(resource);
    });
    Response response = server.getServerError(Request{.inputResponses = Data::InputResponses{{"Throw",{}}}, .uri = "test://resource",});

    ASSERT_TRUE(server.isValid());

    EXPECT_EQ(-32603, response.code);
    EXPECT_EQ("Internal error", response.message);
}


TEST(ServerTest, ResourceTemplateRead)
{
    using Test     = Action::ResourceRead;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    TestResourceTemplate resource;
    ServerTester<Test, Response>  server([&](Server& server)
    {
        server.addResource(resource);
    });
    Response response = server.getServerResponse(Request{.uri = "test://template/Martin/fork"});
    ASSERT_TRUE(server.isValid());

    ASSERT_EQ(2, response.contents.size());
    EXPECT_EQ("text/plain", response.contents[0].mimeType);
    ASSERT_TRUE(response.contents[0].text.has_value());
    ASSERT_FALSE(response.contents[0].blob.has_value());
    EXPECT_EQ("R1 >Martin<", response.contents[0].text.value());

    EXPECT_EQ("application/octet-stream", response.contents[1].mimeType);
    ASSERT_FALSE(response.contents[1].text.has_value());
    ASSERT_TRUE(response.contents[1].blob.has_value());
    EXPECT_EQ("QjEgPk1hcnRpbjw=", response.contents[1].blob.value());
}

TEST(ServerTest, ResourceReadNoSuchResource)
{
    using Test     = Action::ResourceRead;
    using Request  = Test::Request;

    TestPrompt          prompt;
    ServerTester<Test, ErrorIn<>>  server([&](Server& server)
    {
        server.addPrompt(prompt);
    });
    ErrorIn response = server.getServerError(Request{.uri = "http://NotARegisterdResource"});
    ASSERT_TRUE(server.isValid());

    EXPECT_EQ(response.code, -32602);
}

TEST(ServerTest, ToolCall)
{
    using Test     = Action::ToolCall;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    Data::MapPODValue   arguments;

    arguments.insert_or_assign("PropArray", Data::PODValue::scanJSON("[]"));
    arguments.insert_or_assign("PropString", "DataString");
    arguments.insert_or_assign("PropInteger", 5L);
    arguments.insert_or_assign("PropNumber", 5.4);
    arguments.insert_or_assign("PropBool", true);
    arguments.insert_or_assign("PropNull", nullptr);
    arguments.insert_or_assign("PropObject", Data::PODValue::scanJSON("{}"));
    arguments.insert_or_assign("Traffic", "Red");
    arguments.insert_or_assign("Small", "A");
    arguments.insert_or_assign("URI", "http://stuff");

    TestTool            tool;
    ServerTester<Test, Response>  server([&](Server& server)
    {
        server.addTool(tool);
    });
    Response response = server.getServerResponse(Request{.name = "TestTool", .arguments = std::move(arguments)});
    ASSERT_TRUE(server.isValid());

    ASSERT_EQ(10, response.content.size());
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[0]));
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[1]));
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[2]));
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[3]));
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[4]));
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[5]));
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[6]));
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[7]));
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[8]));
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[9]));
    EXPECT_EQ("Prop: PropArray  Type: Array    Value: []", std::get<Data::TextContent>(response.content[0]).text);
    EXPECT_EQ("Prop: PropBool  Type: Bool     Value: true", std::get<Data::TextContent>(response.content[1]).text);
    EXPECT_EQ("Prop: PropInteger  Type: Int      Value: 5", std::get<Data::TextContent>(response.content[2]).text);
    EXPECT_EQ("Prop: PropNull  Type: Null     Value: null", std::get<Data::TextContent>(response.content[3]).text);
    EXPECT_EQ("Prop: PropNumber  Type: Number   Value: 5.4", std::get<Data::TextContent>(response.content[4]).text);
    EXPECT_EQ("Prop: PropObject  Type: Object   Value: {}", std::get<Data::TextContent>(response.content[5]).text);
    EXPECT_EQ("Prop: PropString  Type: String   Value: DataString", std::get<Data::TextContent>(response.content[6]).text);
    EXPECT_EQ("Prop: Small  Type: String   Value: A", std::get<Data::TextContent>(response.content[7]).text);
    EXPECT_EQ("Prop: Traffic  Type: String   Value: Red", std::get<Data::TextContent>(response.content[8]).text);
    EXPECT_EQ("Prop: URI  Type: String   Value: http://stuff", std::get<Data::TextContent>(response.content[9]).text);
}

TEST(ServerTest, ToolCallThrows)
{
    using Test     = Action::ToolCall;
    using Request  = Test::Request;
    using Response = ErrorIn<LogInfoRead>;

    Data::MapPODValue   arguments;

    arguments.insert_or_assign("ThrowServer", 1L);
    arguments.insert_or_assign("PropString", "DataString");

    TestTool            tool;
    ServerTester<Test, Response>  server([&](Server& server)
    {
        server.addTool(tool);
    });
    Response response = server.getServerError(Request{.name = "TestTool", .arguments = std::move(arguments)});
    ASSERT_TRUE(server.isValid());
    EXPECT_EQ(-32, response.code);
    EXPECT_EQ("Bob", response.message);
}

TEST(ServerTest, ToolCallThrowsStandardException)
{
    using Test     = Action::ToolCall;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    Data::MapPODValue   arguments;

    arguments.insert_or_assign("Throw", 1L);
    arguments.insert_or_assign("PropString", "DataString");

    TestTool            tool;
    ServerTester<Test, Response>  server([&](Server& server)
    {
        server.addTool(tool);
    });
    Response response = server.getServerResponse(Request{.name = "TestTool", .arguments = std::move(arguments)});
    ASSERT_TRUE(server.isValid());
    EXPECT_TRUE(response.isError);

#if 0
}

TEST(ServerTest, ResourceReadThrows)
{
    using Test     = Action::ResourceRead;
    using Request  = Test::Request;
    using Response = ErrorIn<LogInfoRead>;
    //using Response = Test::ClientResponse;

    TestResource        resource;
    ServerTester<Test, Response>  server([&](Server& server)
    {
        server.addResource(resource);
    });
    Response response = server.getServerError(Request{.inputResponses = Data::InputResponses{{"Throw",{}}}, .uri = "test://resource",});

    ASSERT_TRUE(server.isValid());

    EXPECT_EQ(-32603, response.code);
    EXPECT_EQ("Internal error", response.message);
#endif
}

TEST(ServerTest, ToolCallNoSuchTool)
{
    using Test     = Action::ToolCall;
    using Request  = Test::Request;

    TestPrompt          prompt;
    ServerTester<Test, ErrorIn<>>  server([&](Server& server)
    {
        server.addPrompt(prompt);
    });
    ErrorIn response = server.getServerError(Request{.name = "NotATool"});
    ASSERT_TRUE(server.isValid());

    EXPECT_EQ(response.code, -32602);
}

TEST(ServerTest, ToolCallNoRequiredParameter)
{
    using Test     = Action::ToolCall;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    TestTool            tool;
    ServerTester<Test, Response>  server([&](Server& server)
    {
        server.addTool(tool);
    });
    Response response = server.getServerResponse(Request{.name = "TestTool"});
    ASSERT_TRUE(server.isValid());

    ASSERT_TRUE(response.isError.has_value());
    EXPECT_TRUE(response.isError.value());
    ASSERT_EQ(1, response.content.size());
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[0]));
    EXPECT_TRUE(std::get<Data::TextContent>(response.content[0]).text.starts_with("Error: Missing required parameter"));
}

TEST(ServerTest, ToolCallGetDefaultValue)
{
    using Test     = Action::ToolCall;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    Data::MapPODValue   arguments;
    arguments.insert_or_assign("PropString", "DataString");     // Required parameter.
    // PropInteger will get a default value.

    TestTool            tool;
    ServerTester<Test, Response>  server([&](Server& server)
    {
        server.addTool(tool);
    });
    Response response  = server.getServerResponse(Request{.name = "TestTool", .arguments = std::move(arguments)});
    ASSERT_TRUE(server.isValid());

    ASSERT_FALSE(response.isError.value_or(false));
    ASSERT_EQ(2, response.content.size());
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[1]));    // PropString
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[0]));    // PropInteger
    ASSERT_EQ("Prop: PropInteger  Type: Int      Value: 42", std::get<Data::TextContent>(response.content[0]).text);
}

TEST(ServerTest, ToolCallAddDefaultValue)
{
    using Test     = Action::ToolCall;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    TestTool            tool;
    ServerTester<Test, Response>  server([&](Server& server)
    {
        server.addTool(tool);
    });
    Response response = server.getServerResponse(Request{.name = "TestTool"});
    ASSERT_TRUE(server.isValid());

    ASSERT_TRUE(response.isError.has_value());
    EXPECT_TRUE(response.isError.value());
    ASSERT_EQ(1, response.content.size());
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[0]));
    EXPECT_TRUE(std::get<Data::TextContent>(response.content[0]).text.starts_with("Error: Missing required parameter"));
}

TEST(ServerTest, ToolCallParameterBadType)
{
    using Test     = Action::ToolCall;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    Data::MapPODValue   arguments;
    arguments.insert_or_assign("PropString", 32L);     // Expected String proving integer

    TestTool            tool;
    ServerTester<Test, Response>  server([&](Server& server)
    {
        server.addTool(tool);
    });
    Response response  = server.getServerResponse(Request{.name = "TestTool", .arguments = std::move(arguments)});
    ASSERT_TRUE(server.isValid());

    ASSERT_TRUE(response.isError.has_value());
    EXPECT_TRUE(response.isError.value());
    ASSERT_EQ(1, response.content.size());
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[0]));
    EXPECT_TRUE(std::get<Data::TextContent>(response.content[0]).text.starts_with("Error: Invalid Type."));
}

TEST(ServerTest, ToolCallParameterBadAnyOf)
{
    using Test     = Action::ToolCall;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    Data::MapPODValue   arguments;
    arguments.insert_or_assign("PropString", "A string");     // Expected String proving integer
    arguments.insert_or_assign("PropBool", 32L);              // Expected Bool or Null proving integer

    TestTool            tool;
    ServerTester<Test, Response>  server([&](Server& server)
    {
        server.addTool(tool);
    });
    Response response  = server.getServerResponse(Request{.name = "TestTool", .arguments = std::move(arguments)});
    ASSERT_TRUE(server.isValid());

    ASSERT_TRUE(response.isError.has_value());
    EXPECT_TRUE(response.isError.value());
    ASSERT_EQ(1, response.content.size());
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[0]));
    EXPECT_TRUE(std::get<Data::TextContent>(response.content[0]).text.starts_with("Error: Invalid Type."));
}

TEST(ServerTest, ToolCallParameterBadEnum)
{
    using Test     = Action::ToolCall;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    Data::MapPODValue   arguments;
    arguments.insert_or_assign("PropString", "A string");     // Expected String proving integer
    arguments.insert_or_assign("Traffic", "Blue");            // Expected value is Red/Amber/Green

    TestTool            tool;
    ServerTester<Test, Response>  server([&](Server& server)
    {
        server.addTool(tool);
    });
    Response response  = server.getServerResponse(Request{.name = "TestTool", .arguments = std::move(arguments)});
    ASSERT_TRUE(server.isValid());

    ASSERT_TRUE(response.isError.has_value());
    EXPECT_TRUE(response.isError.value());
    ASSERT_EQ(1, response.content.size());
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[0]));
    EXPECT_TRUE(std::get<Data::TextContent>(response.content[0]).text.starts_with("Error: Bad Enum."));
}

TEST(ServerTest, ToolCallParameterExceedMax)
{
    using Test     = Action::ToolCall;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    Data::MapPODValue   arguments;
    arguments.insert_or_assign("PropString", "A string");     // Expected String proving integer
    arguments.insert_or_assign("Small", "Blue");              // Expected Blue exceeds size of 3

    TestTool            tool;
    ServerTester<Test, Response>  server([&](Server& server)
    {
        server.addTool(tool);
    });
    Response response  = server.getServerResponse(Request{.name = "TestTool", .arguments = std::move(arguments)});
    ASSERT_TRUE(server.isValid());

    ASSERT_TRUE(response.isError.has_value());
    EXPECT_TRUE(response.isError.value());
    ASSERT_EQ(1, response.content.size());
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[0]));
    EXPECT_TRUE(std::get<Data::TextContent>(response.content[0]).text.starts_with("Error: Bad Length."));
}

TEST(ServerTest, ToolCallParameterInvalidURI)
{
#if 0
    using Test     = Action::ToolCall;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    Data::MapPODValue   arguments;
    arguments.insert_or_assign("PropString", "A string");     // Expected String proving integer
    arguments.insert_or_assign("URI", "http://");             // Bad URI format

    TestTool            tool;
    ServerTester<Test, Response>  server([&](Server& server)
    {
        server.addTool(tool);
    });
    Response response  = server.getServerResponse(Request{.name = "TestTool", .arguments = std::move(arguments)});
    ASSERT_TRUE(server.isValid());

    ASSERT_TRUE(response.isError.has_value());
    EXPECT_TRUE(response.isError.value());
    ASSERT_EQ(1, response.content.size());
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[0]));
    EXPECT_TRUE(std::get<Data::TextContent>(response.content[0]).text.starts_with("Error: Invalid Format URI."));
#endif
}

TEST(ServerTest, ToolCallParameterBadMinimum)
{
    using Test     = Action::ToolCall;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    Data::MapPODValue   arguments;
    arguments.insert_or_assign("PropString", "A string");     // Expected String proving integer
    arguments.insert_or_assign("PropInteger", 1L);            // Minimum value 4

    TestTool            tool;
    ServerTester<Test, Response>  server([&](Server& server)
    {
        server.addTool(tool);
    });
    Response response  = server.getServerResponse(Request{.name = "TestTool", .arguments = std::move(arguments)});
    ASSERT_TRUE(server.isValid());

    ASSERT_TRUE(response.isError.has_value());
    EXPECT_TRUE(response.isError.value());
    ASSERT_EQ(1, response.content.size());
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[0]));
    EXPECT_TRUE(std::get<Data::TextContent>(response.content[0]).text.starts_with("Error: Bad Range."));
}

TEST(ServerTest, ToolCallParameterBadMaximum)
{
    using Test     = Action::ToolCall;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    Data::MapPODValue   arguments;
    arguments.insert_or_assign("PropString", "A string");     // Expected String proving integer
    arguments.insert_or_assign("PropInteger", 200L);          // Maximum value 100

    TestTool            tool;
    ServerTester<Test, Response>  server([&](Server& server)
    {
        server.addTool(tool);
    });
    Response response  = server.getServerResponse(Request{.name = "TestTool", .arguments = std::move(arguments)});
    ASSERT_TRUE(server.isValid());

    ASSERT_TRUE(response.isError.has_value());
    EXPECT_TRUE(response.isError.value());
    ASSERT_EQ(1, response.content.size());
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[0]));
    EXPECT_TRUE(std::get<Data::TextContent>(response.content[0]).text.starts_with("Error: Bad Range."));
}

TEST(ServerTest, ToolCallParameterBadMinimumNumber)
{
    using Test     = Action::ToolCall;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    Data::MapPODValue   arguments;
    arguments.insert_or_assign("PropString", "A string");     // Expected String proving integer
    arguments.insert_or_assign("PropNumber", 1.25);           // Minimum value 5.25

    TestTool            tool;
    ServerTester<Test, Response>  server([&](Server& server)
    {
        server.addTool(tool);
    });
    Response response  = server.getServerResponse(Request{.name = "TestTool", .arguments = std::move(arguments)});
    ASSERT_TRUE(server.isValid());

    ASSERT_TRUE(response.isError.has_value());
    EXPECT_TRUE(response.isError.value());
    ASSERT_EQ(1, response.content.size());
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[0]));
    EXPECT_TRUE(std::get<Data::TextContent>(response.content[0]).text.starts_with("Error: Bad Range."));
}

TEST(ServerTest, ToolCallParameterBadMaximumNumber)
{
    using Test     = Action::ToolCall;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    Data::MapPODValue   arguments;
    arguments.insert_or_assign("PropString", "A string");     // Expected String proving integer
    arguments.insert_or_assign("PropNumber", 256.78);         // Maximum value 255.75

    TestTool            tool;
    ServerTester<Test, Response>  server([&](Server& server)
    {
        server.addTool(tool);
    });
    Response response  = server.getServerResponse(Request{.name = "TestTool", .arguments = std::move(arguments)});
    ASSERT_TRUE(server.isValid());

    ASSERT_TRUE(response.isError.has_value());
    EXPECT_TRUE(response.isError.value());
    ASSERT_EQ(1, response.content.size());
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[0]));
    EXPECT_TRUE(std::get<Data::TextContent>(response.content[0]).text.starts_with("Error: Bad Range."));
}

TEST(ServerTest, ToolCallExtraParameterNotAllowed)
{
    using Test     = Action::ToolCall;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    Data::MapPODValue   arguments;
    arguments.insert_or_assign("PropString", "A string");     // Expected String proving integer
    arguments.insert_or_assign("InvalidArg", 256.78);         // Maximum value 255.75

    TestTool            tool;
    ServerTester<Test, Response>  server([&](Server& server)
    {
        server.addTool(tool);
    });
    Response response  = server.getServerResponse(Request{.name = "TestTool", .arguments = std::move(arguments)});
    ASSERT_TRUE(server.isValid());

    ASSERT_TRUE(response.isError.has_value());
    EXPECT_TRUE(response.isError.value());
    ASSERT_EQ(1, response.content.size());
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[0]));
    EXPECT_TRUE(std::get<Data::TextContent>(response.content[0]).text.starts_with("Error: Extra parameter were not allowed InvalidArg"));
}

class ToolInputFromRequest: public ServerType::Tool
{
    public:
        ToolInputFromRequest()
        {
            name = "trigger-elicitation-request";
        }
        virtual void call(ServerType::ServerToolTransport& toolTransport, Data::MapPODValue const& values, Data::InputResponses const& input) override
        {
            toolTransport.sendInputRequest("form", Data::ElicitRequestParams{true, "form", Schema{}.addProperty(Zod{"name", Data::PODType::String})});
            EXPECT_EQ(1, values.size());
            EXPECT_EQ(0, input.size());
        }
};

    // std::stringstream       input{R"({"jsonrpc":"2.0", "id": 1, "method": "tools/call", "params": {"name":"trigger-elicitation-request","arguments":{"a":1},"inputResponses":{"form":{"action":"accept","content":{"firstLine":"It was a dark and stormy night.C","integer":100,"number":3.1415,"untitledSingleSelectEnum":"Rachel","untitledMultipleSelectEnum":["Guitar","Piano"],"titledSingleSelectEnum":"hero-2","titledMultipleSelectEnum":["fish-1","fish-2"],"legacyTitledEnum":"pet-2","name":"A","check":true,"email":"D","homepage":"E","birthdate":"F"}}}}})"};
TEST(ServerTest, ToolAsksForInput)
{
    ThorsLogLevelSet(9);

    std::stringstream       input{R"({"jsonrpc":"2.0", "id": 1, "method": "tools/call", "params": {"name":"trigger-elicitation-request","arguments":{"a":1}}})"};
    std::stringstream       output;

    Transport               transport{input, output};

    ServerConfig            config{};
    Server                  server{std::move(config), transport};

    ToolInputFromRequest    tool;
    server.addTool(tool);

    server.run();
    EXPECT_EQ(R"({"jsonrpc":"2.0","id":1,"result":{"resultType":"input_required","inputRequests":{"form":{"method":"elicitation/create","params":{"mode":"form","message":"form","requestedSchema":{"$schema":"https://json-schema.org/draft/2020-12/schema","type":"object","properties":{"name":{"type":"string"}}}}}}}})" "\n", output.str());

    std::cerr << "out: " << output.str() << "\n";

}

