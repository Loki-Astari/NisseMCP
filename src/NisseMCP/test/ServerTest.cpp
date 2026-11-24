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
    ThorsLogLevelSet(9);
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
    ThorsLogLevelSet(9);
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
    ThorsLogLevelSet(9);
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
TEST(ServerTest, DiscoveryWithResource)
{
    ThorsLogLevelSet(9);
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
            toolTransport.sendContent(Data::TextContent{.text = "Test Text"});
        }
};
TEST(ServerTest, DiscoveryWithTool)
{
    ThorsLogLevelSet(9);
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
    ThorsLogLevelSet(9);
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
    ThorsLogLevelSet(9);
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

TEST(ServerTest, ToolList)
{
    ThorsLogLevelSet(9);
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
    ThorsLogLevelSet(9);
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

TEST(ServerTest, ResourceRead)
{
    ThorsLogLevelSet(9);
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

TEST(ServerTest, ToolCall)
{
    ThorsLogLevelSet(9);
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

    arguments.insert_or_assign("PropArray", Data::PODValue{Data::PODSpecial::Array, std::move(array)});
    arguments.insert_or_assign("PropString", "DataString");
    arguments.insert_or_assign("PropInteger", 5L);
    arguments.insert_or_assign("PropBool", true);
    arguments.insert_or_assign("PropNull", nullptr);
    arguments.insert_or_assign("PropObject", Data::PODValue{Data::PODSpecial::Object, std::move(object)});

    Request     request{.name = "TestTool", .arguments = arguments};

    in << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{1, Test::method, request}, streamConfig) << "\n";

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

    ASSERT_EQ(1, response.content.size());
    ASSERT_TRUE(std::holds_alternative<Data::TextContent>(response.content[0]));
    EXPECT_EQ("Test Text", std::get<Data::TextContent>(response.content[0]).text);
}
#if 0
Server::Server(ServerArgs&& inArgs, Transport& transport)
    : Reactor{transport}
    , args{std::move(inArgs)}
    , transport{transport}
{

bool ServerType::Tool::getBool(typename Data::MapJSONObject::value_type& arg) const
{
    std::string_view view = arg.second.getView();
    if (view == "true") {
        return true;
    }
    if (view == "false") {
        return false;
    }
    throw std::runtime_error(std::format("{}{}{}{}{}",
                                            "Invalid type: Expecting boolean. But parameter '",
                                            arg.first,
                                            "' has the value >",
                                            view,
                                            "<"));
}

void* ServerType::Tool::getNull(typename Data::MapJSONObject::value_type& arg) const
{
    std::string_view view = arg.second.getView();
    if (view == "null") {
        return static_cast<void*>(nullptr);
    }
    throw std::runtime_error(std::format("{}{}{}{}{}",
                                            "Invalid type: Expecting null. But parameter '",
                                            arg.first,
                                            "' has the value >",
                                            view,
                                            "<"));
}

std::string ServerType::Tool::getString(typename Data::MapJSONObject::value_type& arg) const
{
    std::string_view view = arg.second.getView();
    if (view.size() >= 2 && view[0] == '"' && view[view.size() - 1] == '"') {
        return std::string{view.substr(1, view.size() - 2)};
    }
    throw std::runtime_error(std::format("{}{}{}{}{}",
                                            "Invalid type: Expecting string. But parameter '",
                                            arg.first,
                                            "' has the value >",
                                            view,
                                            "<"));
}

long ServerType::Tool::getInt(typename Data::MapJSONObject::value_type& arg) const
{
    std::string_view view = arg.second.getView();
    long result;
    char const* viewStart = &view[0];
    char const* viewEnd   = &view[view.size()];
    auto [ptr, ec] = std::from_chars(viewStart, viewEnd, result);
    if (ec == std::errc() && ptr == viewEnd) {
        return result;
    }

    throw std::runtime_error(std::format("{}{}{}{}{}",
                                            "Invalid type: Expecting integer. But parameter '",
                                            arg.first,
                                            "' has the value >",
                                            view,
                                            "<"));
}

Data::JSONObject ServerType::Tool::getArray(typename Data::MapJSONObject::value_type& arg) const
{
    std::string_view view = arg.second.getView();
    if (view.size() >= 2 && view[0] == '[' && view[view.size() - 1] == ']') {
        return std::move(arg.second);
    }
    throw std::runtime_error(std::format("{}{}{}{}{}",
                                            "Invalid type: Expecting array. But parameter '",
                                            arg.first,
                                            "' has the value >",
                                            view,
                                            "<"));
}

Data::JSONObject ServerType::Tool::getObject(typename Data::MapJSONObject::value_type& arg) const
{
    std::string_view view = arg.second.getView();
    if (view.size() >= 2 && view[0] == '{' && view[view.size() - 1] == '}') {
        return std::move(arg.second);
    }
    throw std::runtime_error(std::format("{}{}{}{}{}",
                                            "Invalid type: Expecting object. But parameter '",
                                            arg.first,
                                            "' has the value >",
                                            view,
                                            "<"));
}

double ServerType::Tool::getNumber(typename Data::MapJSONObject::value_type& arg) const
{
    std::string_view view = arg.second.getView();
    double result;
    char const* viewStart = &view[0];
    char const* viewEnd   = &view[view.size()];
    auto [ptr, ec] = std::from_chars(viewStart, viewEnd, result);
    if (ec == std::errc() && ptr == viewEnd) {
        return result;
    }

    throw std::runtime_error(std::format("{}{}{}{}{}",
                                            "Invalid type: Expecting double. But parameter '",
                                            arg.first,
                                            "' has the value >",
                                            view,
                                            "<"));
}

void ServerType::Tool::extractParm(Data::PODValueMap& values, Data::OptMapJSONObject& optArguments) const
{
    if (optArguments.has_value()) {

        Data::MapJSONObject& arguments = optArguments.value();

        // Pull data from the input.
        for (auto& arg: arguments) {
            auto find = inputSchema.properties.find(arg.first);
            Data::PODType argType = find == std::end(inputSchema.properties) ? Data::PODType::String : find->second.type.value_or(Data::PODType::String);
            switch (argType)
            {
                case Data::PODType::String:    values.insert_or_assign(arg.first, getString(arg));     break;
                case Data::PODType::Boolean:   values.insert_or_assign(arg.first, getBool(arg));       break;
                case Data::PODType::Integer:   values.insert_or_assign(arg.first, getInt(arg));        break;
                case Data::PODType::Number:    values.insert_or_assign(arg.first, getNumber(arg));     break;
                case Data::PODType::Array:     values.insert_or_assign(arg.first, getArray(arg));      break;
                case Data::PODType::Object:    values.insert_or_assign(arg.first, getObject(arg));     break;
                case Data::PODType::Null:      values.insert_or_assign(arg.first, getNull(arg));       break;
            }
        }
    }

    // check required parameters.
    if (inputSchema.required.has_value()) {
        std::string missing;
        std::string sep;
        for (auto const& required: inputSchema.required.value()) {
            auto find = values.find(required);
            if (find == std::end(values)) {
                missing += sep + required;
                sep = ", ";
            }
        }
        if (!missing.empty()) {
            // TODO: missing required parameter.
            throw std::runtime_error("Missing parameter(s): "s + missing);
        }
    }

    // provide default values for properties that are not provided.
    for (auto const& property: inputSchema.properties) {
        auto find = values.find(property.first);
        if (find == std::end(values) && property.second.defaultValue.has_value()) {
            values.insert_or_assign(property.first, property.second.defaultValue.value());
        }
    }
}
#endif
