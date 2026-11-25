#include <gtest/gtest.h>
#include "Common.h"
#include "DataCommon.h"
#include "DataContent.h"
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
    ServerArgs          args{"test", "1.0"};
    Transport           transport{in, out};
    Server              server{std::move(args), transport};
}

ThorsAnvil::Serialize::PrinterConfig  streamConfig{ThorsAnvil::Serialize::OutputType::Stream};

TEST(ServerTest, DiscoverySimpleInput)
{
    using Test     = Action::DiscoverRequest;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    std::stringstream   in;
    in << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{1, Test::method, Request{}}, streamConfig) << "\n";

    std::stringstream   out;
    ServerArgs          args{"test", "1.0", "we want to test"};
    Transport           transport{in, out};
    Server              server{std::move(args), transport};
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

TEST(ServerTest, DiscoveryMultipleSupportedVersions)
{
    using Test     = Action::DiscoverRequest;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    std::stringstream   in;
    in << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{1, Test::method, Request{}}, streamConfig) << "\n";

    std::stringstream   out;
    ServerArgs          args{"test", "1.0", "we want to test"};
    args.addSupportedVersion(Version::v2025_03_26).addSupportedVersion(Version::v2025_11_25);
    Transport           transport{in, out};
    Server              server{std::move(args), transport};
    server.run();

    // Get the JsonRPC output.
    JsonRPCInput responseRPC;
    bool ok = false;
    if (out.str() >> ThorsAnvil::Serialize::jsonImporter(responseRPC)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

    ASSERT_TRUE(responseRPC.result.has_value());

    Response    response;
    ok = false;
    if (responseRPC.result.value().getView() >> ThorsAnvil::Serialize::jsonImporter(response)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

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
        virtual Data::PromptMessages execute(Data::ArgumentValues const& arguments) const override
        {
            return Data::PromptMessages{Data::PromptMessage{Data::Role::user, {}}, Data::PromptMessage{Data::Role::user, {}}};
        }
};
TEST(ServerTest, DiscoveryWithPrompt)
{
    using Test     = Action::DiscoverRequest;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    std::stringstream   in;
    in << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{1, Test::method, Request{}}, streamConfig) << "\n";

    std::stringstream   out;
    ServerArgs          args{"test", "1.0", "we want to test"};
    Transport           transport{in, out};
    Server              server{std::move(args), transport};
    TestPrompt          prompt;
    server.addPrompt(prompt);
    server.run();

    // Get the JsonRPC output.
    JsonRPCInput responseRPC;
    bool ok = false;
    if (out.str() >> ThorsAnvil::Serialize::jsonImporter(responseRPC)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

    ASSERT_TRUE(responseRPC.result.has_value());

    Response    response;
    ok = false;
    if (responseRPC.result.value().getView() >> ThorsAnvil::Serialize::jsonImporter(response)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

    EXPECT_TRUE(response.capabilities.prompts.has_value());
}
struct TestResource: ServerType::Resource
{
    public:
        TestResource(): ServerType::Resource{"test://resource"} {}
        virtual void getResource(ServerResourceTransport& resourceTransport, TemplateValueMap const& val) const override
        {
            resourceTransport.getOutput("test://resource", Data::ResourceContentType::Text) << "R1";
            resourceTransport.getOutput("test://resource#blob", Data::ResourceContentType::Blob) << "B1";
        }
};
struct TestResourceTemplate: ServerType::Resource
{
    public:
        TestResourceTemplate(): ServerType::Resource{"test://template/{Bob}/fork"} {}
        virtual void getResource(ServerResourceTransport& resourceTransport, TemplateValueMap const& val) const override
        {
            using namespace std::string_literals;
            auto find = val.find("Bob");
            std::string const& bob = find == std::end(val) ? "<Not Found>"s : find->second;
            resourceTransport.getOutput("test://template", Data::ResourceContentType::Text) << "R1 >" << bob << "<";
            resourceTransport.getOutput("test://template#blob", Data::ResourceContentType::Blob) << "B1 >" << bob << "<";
        }
};
TEST(ServerTest, DiscoveryWithResource)
{
    using Test     = Action::DiscoverRequest;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    std::stringstream   in;
    in << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{1, Test::method, Request{}}, streamConfig) << "\n";

    std::stringstream   out;
    ServerArgs          args{"test", "1.0", "we want to test"};
    Transport           transport{in, out};
    Server              server{std::move(args), transport};
    TestResource        resource;
    server.addResource(resource);
    server.run();

    // Get the JsonRPC output.
    JsonRPCInput responseRPC;
    bool ok = false;
    if (out.str() >> ThorsAnvil::Serialize::jsonImporter(responseRPC)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

    ASSERT_TRUE(responseRPC.result.has_value());

    Response    response;
    ok = false;
    if (responseRPC.result.value().getView() >> ThorsAnvil::Serialize::jsonImporter(response)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

    EXPECT_TRUE(response.capabilities.resources.has_value());
}

TEST(ServerTest, DiscoveryWithResourceTemplate)
{
    using Test     = Action::DiscoverRequest;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    std::stringstream   in;
    in << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{1, Test::method, Request{}}, streamConfig) << "\n";

    std::stringstream   out;
    ServerArgs          args{"test", "1.0", "we want to test"};
    Transport           transport{in, out};
    Server              server{std::move(args), transport};
    TestResourceTemplate resource;
    server.addResource(resource);
    server.run();

    // Get the JsonRPC output.
    JsonRPCInput responseRPC;
    bool ok = false;
    if (out.str() >> ThorsAnvil::Serialize::jsonImporter(responseRPC)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

    ASSERT_TRUE(responseRPC.result.has_value());

    Response    response;
    ok = false;
    if (responseRPC.result.value().getView() >> ThorsAnvil::Serialize::jsonImporter(response)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

    EXPECT_TRUE(response.capabilities.resources.has_value());
}

struct TestTool: ServerType::Tool
{
    public:
        TestTool()
        {
            name = "TestTool";
            inputSchema = Schema{"schema://A"}
                            .addProperty(Zod{"PropString", Data::PODType::String}.isRequired())
                            .addProperty(Zod{"PropInteger", Data::PODType::Integer})
                            .addProperty(Zod{"PropNumber", Data::PODType::Number})
                            .addProperty(Zod{"PropBool", Data::PODType::Boolean})
                            .addProperty(Zod{"PropNull", Data::PODType::Null})
                            .addProperty(Zod{"PropArray", Data::PODType::Array})
                            .addProperty(Zod{"PropObject", Data::PODType::Object});
        }
        virtual void call(ServerToolTransport& toolTransport, Data::PODValueMap const& values) override
        {
            for (auto const& v: values) {
                switch (v.second.getType())
                {
                    case Data::PODType::String:     toolTransport.sendContent(Data::TextContent{.text = std::format("Prop: {}  Type: String   Value: {}", v.first, v.second.getData<std::string>() )});break;
                    case Data::PODType::Boolean:    toolTransport.sendContent(Data::TextContent{.text = std::format("Prop: {}  Type: Bool     Value: {}", v.first, v.second.getData<bool>())});break;
                    case Data::PODType::Integer:    toolTransport.sendContent(Data::TextContent{.text = std::format("Prop: {}  Type: Int      Value: {}", v.first, v.second.getData<long>())});break;
                    case Data::PODType::Number:     toolTransport.sendContent(Data::TextContent{.text = std::format("Prop: {}  Type: Number   Value: {}", v.first, v.second.getData<double>())});break;
                    case Data::PODType::Array:      toolTransport.sendContent(Data::TextContent{.text = std::format("Prop: {}  Type: Array    Value: {}", v.first, v.second.getData<Data::JSONObject>().getView())});break;
                    case Data::PODType::Object:     toolTransport.sendContent(Data::TextContent{.text = std::format("Prop: {}  Type: Object   Value: {}", v.first, v.second.getData<Data::JSONObject>().getView())});break;
                    case Data::PODType::Null:       toolTransport.sendContent(Data::TextContent{.text = std::format("Prop: {}  Type: Null     Value: null", v.first)});
                }
            }
        }
};
TEST(ServerTest, DiscoveryWithTool)
{
    using Test     = Action::DiscoverRequest;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    std::stringstream   in;
    in << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{1, Test::method, Request{}}, streamConfig) << "\n";

    std::stringstream   out;
    ServerArgs          args{"test", "1.0", "we want to test"};
    Transport           transport{in, out};
    Server              server{std::move(args), transport};
    TestTool            tool;
    server.addTool(tool);
    server.run();

    // Get the JsonRPC output.
    JsonRPCInput responseRPC;
    bool ok = false;
    if (out.str() >> ThorsAnvil::Serialize::jsonImporter(responseRPC)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

    ASSERT_TRUE(responseRPC.result.has_value());

    Response    response;
    ok = false;
    if (responseRPC.result.value().getView() >> ThorsAnvil::Serialize::jsonImporter(response)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

    EXPECT_TRUE(response.capabilities.tools.has_value());
}

TEST(ServerTest, PromptList)
{
    using Test     = Action::PromptList;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    std::stringstream   in;
    in << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{1, Test::method, Request{}}, streamConfig) << "\n";

    std::stringstream   out;
    ServerArgs          args{"test", "1.0", "we want to test"};
    Transport           transport{in, out};
    Server              server{std::move(args), transport};
    TestPrompt          prompt;
    server.addPrompt(prompt);
    server.addPrompt(prompt);
    server.addPrompt(prompt);
    server.addPrompt(prompt);
    server.run();

    // Get the JsonRPC output.
    JsonRPCInput responseRPC;
    bool ok = false;
    if (out.str() >> ThorsAnvil::Serialize::jsonImporter(responseRPC)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

    ASSERT_TRUE(responseRPC.result.has_value());

    Response    response;
    ok = false;
    if (responseRPC.result.value().getView() >> ThorsAnvil::Serialize::jsonImporter(response)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

    EXPECT_EQ(4, response.prompts.size());
}
TEST(ServerTest, ResourceList)
{
    using Test     = Action::ResourceList;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    std::stringstream   in;
    in << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{1, Test::method, Request{}}, streamConfig) << "\n";

    std::stringstream   out;
    ServerArgs          args{"test", "1.0", "we want to test"};
    Transport           transport{in, out};
    Server              server{std::move(args), transport};
    TestResource        resource;
    server.addResource(resource);
    server.addResource(resource);
    server.addResource(resource);
    server.run();

    // Get the JsonRPC output.
    JsonRPCInput responseRPC;
    bool ok = false;
    if (out.str() >> ThorsAnvil::Serialize::jsonImporter(responseRPC)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

    ASSERT_TRUE(responseRPC.result.has_value());

    Response    response;
    ok = false;
    if (responseRPC.result.value().getView() >> ThorsAnvil::Serialize::jsonImporter(response)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

    EXPECT_EQ(3, response.resources.size());
}

TEST(ServerTest, ResourceTemplateList)
{
    using Test     = Action::ResourceTemplatesList;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    std::stringstream   in;
    in << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{1, Test::method, Request{}}, streamConfig) << "\n";

    std::stringstream   out;
    ServerArgs          args{"test", "1.0", "we want to test"};
    Transport           transport{in, out};
    Server              server{std::move(args), transport};
    TestResourceTemplate resource;
    server.addResource(resource);
    server.addResource(resource);
    server.addResource(resource);
    server.run();

    // Get the JsonRPC output.
    JsonRPCInput responseRPC;
    bool ok = false;
    if (out.str() >> ThorsAnvil::Serialize::jsonImporter(responseRPC)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

    ASSERT_TRUE(responseRPC.result.has_value());

    Response    response;
    ok = false;
    if (responseRPC.result.value().getView() >> ThorsAnvil::Serialize::jsonImporter(response)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

    EXPECT_EQ(3, response.resourceTemplates.size());
}

TEST(ServerTest, ToolList)
{
    using Test     = Action::ToolList;
    using Request  = Test::Request;
    using Response = Test::ClientResponse;

    std::stringstream   in;
    in << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{1, Test::method, Request{}}, streamConfig) << "\n";

    std::stringstream   out;
    ServerArgs          args{"test", "1.0", "we want to test"};
    Transport           transport{in, out};
    Server              server{std::move(args), transport};
    TestTool            tool;
    server.addTool(tool);
    server.addTool(tool);
    server.addTool(tool);
    server.addTool(tool);
    server.addTool(tool);
    server.run();

    // Get the JsonRPC output.
    JsonRPCInput responseRPC;
    bool ok = false;
    if (out.str() >> ThorsAnvil::Serialize::jsonImporter(responseRPC)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

    ASSERT_TRUE(responseRPC.result.has_value());

    Response    response;
    ok = false;
    if (responseRPC.result.value().getView() >> ThorsAnvil::Serialize::jsonImporter(response)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

    EXPECT_EQ(5, response.tools.size());
}

TEST(ServerTest, PromptGet)
{
    using Test     = Action::PromptGet;
    using Request  = Test::Request;
    using Response = Test::Response;

    std::stringstream   in;
    in << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{1, Test::method, Request{.name = "TestPrompt"}}, streamConfig) << "\n";

    std::stringstream   out;
    ServerArgs          args{"test", "1.0", "we want to test"};
    Transport           transport{in, out};
    Server              server{std::move(args), transport};
    TestPrompt          prompt;
    server.addPrompt(prompt);
    server.run();

    // Get the JsonRPC output.
    JsonRPCInput responseRPC;
    bool ok = false;
    if (out.str() >> ThorsAnvil::Serialize::jsonImporter(responseRPC)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

    ASSERT_TRUE(responseRPC.result.has_value());

    Response    response;
    ok = false;
    if (responseRPC.result.value().getView() >> ThorsAnvil::Serialize::jsonImporter(response)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

    EXPECT_EQ(2, response.messages.size());
}

TEST(ServerTest, PromptGetNoSuchPrompt)
{
    using Test     = Action::PromptGet;
    using Request  = Test::Request;
    using Response = Test::Response;

    std::stringstream   in;
    in << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{1, Test::method, Request{.name = "BadPrompt"}}, streamConfig) << "\n";

    std::stringstream   out;
    ServerArgs          args{"test", "1.0", "we want to test"};
    Transport           transport{in, out};
    Server              server{std::move(args), transport};
    TestPrompt          prompt;
    server.addPrompt(prompt);
    server.run();

    // Get the JsonRPC output.
    JsonRPCInput responseRPC;
    bool ok = false;
    if (out.str() >> ThorsAnvil::Serialize::jsonImporter(responseRPC)) {
        ok = true;
    }
    ASSERT_TRUE(ok);
    ASSERT_TRUE(responseRPC.error.has_value());

    ErrorIn    response;
    ok = false;
    if (responseRPC.error.value().getView() >> ThorsAnvil::Serialize::jsonImporter(response)) {
        ok = true;
    }
    ASSERT_TRUE(ok);
    EXPECT_EQ(response.code, -32602);
}

TEST(ServerTest, ResourceRead)
{
    using Test     = Action::ResourceRead;
    using Request  = Test::Request;
    using Response = Test::Response;

    std::stringstream   in;
    in << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{1, Test::method, Request{.uri = "test://resource"}}, streamConfig) << "\n";

    std::stringstream   out;
    ServerArgs          args{"test", "1.0", "we want to test"};
    Transport           transport{in, out};
    Server              server{std::move(args), transport};
    TestResource        resource;
    server.addResource(resource);
    server.run();

    // Get the JsonRPC output.
    JsonRPCInput responseRPC;
    bool ok = false;
    if (out.str() >> ThorsAnvil::Serialize::jsonImporter(responseRPC)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

    ASSERT_TRUE(responseRPC.result.has_value());

    Response    response;
    ok = false;
    if (responseRPC.result.value().getView() >> ThorsAnvil::Serialize::jsonImporter(response)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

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

TEST(ServerTest, ResourceTemplateRead)
{
    using Test     = Action::ResourceRead;
    using Request  = Test::Request;
    using Response = Test::Response;

    std::stringstream   in;
    in << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{1, Test::method, Request{.uri = "test://template/Martin/fork"}}, streamConfig) << "\n";

    std::stringstream   out;
    ServerArgs          args{"test", "1.0", "we want to test"};
    Transport           transport{in, out};
    Server              server{std::move(args), transport};
    TestResourceTemplate resource;
    server.addResource(resource);
    server.run();

    // Get the JsonRPC output.
    JsonRPCInput responseRPC;
    bool ok = false;
    if (out.str() >> ThorsAnvil::Serialize::jsonImporter(responseRPC)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

    ASSERT_TRUE(responseRPC.result.has_value());

    Response    response;
    ok = false;
    if (responseRPC.result.value().getView() >> ThorsAnvil::Serialize::jsonImporter(response)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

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
    using Response = Test::Response;

    std::stringstream   in;
    in << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{1, Test::method, Request{.uri = "http://NotARegisterdResource"}}, streamConfig) << "\n";

    std::stringstream   out;
    ServerArgs          args{"test", "1.0", "we want to test"};
    Transport           transport{in, out};
    Server              server{std::move(args), transport};
    TestPrompt          prompt;
    server.addPrompt(prompt);
    server.run();

    // Get the JsonRPC output.
    JsonRPCInput responseRPC;
    bool ok = false;
    if (out.str() >> ThorsAnvil::Serialize::jsonImporter(responseRPC)) {
        ok = true;
    }
    ASSERT_TRUE(ok);
    ASSERT_TRUE(responseRPC.error.has_value());

    ErrorIn    response;
    ok = false;
    if (responseRPC.error.value().getView() >> ThorsAnvil::Serialize::jsonImporter(response)) {
        ok = true;
    }
    ASSERT_TRUE(ok);
    EXPECT_EQ(response.code, -32602);
}

TEST(ServerTest, ToolCall)
{
    using Test     = Action::ToolCall;
    using Request  = Test::Request;
    using Response = Test::Response;

    std::stringstream   in;
    Data::PODValueMap   arguments;
    Data::JSONObject  array;
    array.openArray();
    array.closeArray();
    Data::JSONObject    object;
    object.openMap();
    object.closeMap();
    Data::JSONObject    object1;
    object1.openMap();
    object1.closeMap();

    arguments.insert_or_assign("PropArray", Data::PODValue{Data::PODSpecial::Array, std::move(array)});
    arguments.insert_or_assign("PropString", "DataString");
    arguments.insert_or_assign("PropInteger", 5L);
    arguments.insert_or_assign("PropNumber", 5.4);
    arguments.insert_or_assign("PropBool", true);
    arguments.insert_or_assign("PropNull", nullptr);
    arguments.insert_or_assign("PropObject", Data::PODValue{Data::PODSpecial::Object, std::move(object)});

    // Request     request{.name = "TestTool", .arguments = arguments};

    in << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{1, Test::method, Request{.name = "TestTool", .arguments = std::move(arguments)}}, streamConfig) << "\n";

    std::stringstream   out;
    ServerArgs          args{"test", "1.0", "we want to test"};
    Transport           transport{in, out};
    Server              server{std::move(args), transport};
    TestTool            tool;
    server.addTool(tool);
    server.run();

    // Get the JsonRPC output.
    JsonRPCInput responseRPC;
    bool ok = false;
    if (out.str() >> ThorsAnvil::Serialize::jsonImporter(responseRPC)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

    ASSERT_TRUE(responseRPC.result.has_value());

    Response    response;
    ok = false;
    if (responseRPC.result.value().getView() >> ThorsAnvil::Serialize::jsonImporter(response)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

    ASSERT_EQ(7, response.content.size());
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[0]));
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[1]));
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[2]));
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[3]));
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[4]));
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[5]));
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[6]));
    EXPECT_EQ("Prop: PropArray  Type: Array    Value: []", std::get<Data::TextContent>(response.content[0]).text);
    EXPECT_EQ("Prop: PropBool  Type: Bool     Value: true", std::get<Data::TextContent>(response.content[1]).text);
    EXPECT_EQ("Prop: PropInteger  Type: Int      Value: 5", std::get<Data::TextContent>(response.content[2]).text);
    EXPECT_EQ("Prop: PropNull  Type: Null     Value: null", std::get<Data::TextContent>(response.content[3]).text);
    EXPECT_EQ("Prop: PropNumber  Type: Number   Value: 5.4", std::get<Data::TextContent>(response.content[4]).text);
    EXPECT_EQ("Prop: PropObject  Type: Object   Value: {}", std::get<Data::TextContent>(response.content[5]).text);
    EXPECT_EQ("Prop: PropString  Type: String   Value: DataString", std::get<Data::TextContent>(response.content[6]).text);
}

TEST(ServerTest, ToolCallNoSuchTool)
{
    using Test     = Action::ToolCall;
    using Request  = Test::Request;
    using Response = Test::Response;

    std::stringstream   in;
    in << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{1, Test::method, Request{.name = "NotATool"}}, streamConfig) << "\n";

    std::stringstream   out;
    ServerArgs          args{"test", "1.0", "we want to test"};
    Transport           transport{in, out};
    Server              server{std::move(args), transport};
    TestPrompt          prompt;
    server.addPrompt(prompt);
    server.run();

    // Get the JsonRPC output.
    JsonRPCInput responseRPC;
    bool ok = false;
    if (out.str() >> ThorsAnvil::Serialize::jsonImporter(responseRPC)) {
        ok = true;
    }
    ASSERT_TRUE(ok);
    ASSERT_TRUE(responseRPC.error.has_value());

    ErrorIn    response;
    ok = false;
    if (responseRPC.error.value().getView() >> ThorsAnvil::Serialize::jsonImporter(response)) {
        ok = true;
    }
    ASSERT_TRUE(ok);
    EXPECT_EQ(response.code, -32602);
}


