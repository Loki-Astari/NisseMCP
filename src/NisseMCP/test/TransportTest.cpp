#include <gtest/gtest.h>
#include "ThorSerialize/JsonThor.h"
#include "JsonRPC.h"
#include "JsonPrompt.h"
#include "Transport.h"
#include <sstream>

using namespace ThorsAnvil::Nisse::MCP;

TEST(TransportTest, SendRequest)
{
    std::istringstream        input;
    std::ostringstream        output;

    Transport           transport(input, output);

    // Send a discovery request.
    transport.sendRequest<Json::PromptList>(Json::PaginatedRequestParams{}, [](Json::ListPromptsResultDecode const&){});

    std::string     result = output.str();
    // The output should be more than just one character. Because it has at least a new line.
    ASSERT_GT(result.size(), 1);
    // The last character is a new line character.
    EXPECT_EQ('\n', result.back());
    // There are no other new line characters on the line.
    auto find = result.find('\n');
    EXPECT_EQ(result.size() - 1, find);


    JsonRPCInput    check;
    result >> ThorsAnvil::Serialize::jsonImporter(check);

    EXPECT_EQ("2.0", check.jsonrpc);
    ASSERT_TRUE(check.id.has_value());
    ASSERT_TRUE(std::holds_alternative<long>(check.id.value()));
    EXPECT_NE(0, std::get<long>(check.id.value()));
    ASSERT_TRUE(check.method.has_value());
    EXPECT_NE("", check.method.value());
    EXPECT_TRUE(check.params.has_value());
    EXPECT_FALSE(check.result.has_value());
    EXPECT_FALSE(check.error.has_value());
}

TEST(TransportTest, SendNotification)
{
    std::istringstream        input;
    std::ostringstream        output;

    Transport           transport(input, output);

    // Send a discovery request.
    transport.sendNotification<Json::PromptListChangedNotification>(Json::NotificationParams{});

    std::string     result = output.str();
    // The output should be more than just one character. Because it has at least a new line.
    ASSERT_GT(result.size(), 1);
    // The last character is a new line character.
    EXPECT_EQ('\n', result.back());
    // There are no other new line characters on the line.
    auto find = result.find('\n');
    EXPECT_EQ(result.size() - 1, find);


    JsonRPCInput    check;
    result >> ThorsAnvil::Serialize::jsonImporter(check);

    EXPECT_EQ("2.0", check.jsonrpc);
    ASSERT_FALSE(check.id.has_value());
    EXPECT_NE("", check.method);
    EXPECT_TRUE(check.params.has_value());
    EXPECT_FALSE(check.result.has_value());
    EXPECT_FALSE(check.error.has_value());
}

TEST(TransportTest, sendResponse)
{
    std::istringstream        input;
    std::ostringstream        output;

    Transport           transport(input, output);

    // Send a discovery request.
    transport.sendResponse<Json::PromptList>(101, Json::ListPromptsResult{});

    std::string     result = output.str();
    // The output should be more than just one character. Because it has at least a new line.
    ASSERT_GT(result.size(), 1);
    // The last character is a new line character.
    EXPECT_EQ('\n', result.back());
    // There are no other new line characters on the line.
    auto find = result.find('\n');
    EXPECT_EQ(result.size() - 1, find);


    JsonRPCInput    check;
    result >> ThorsAnvil::Serialize::jsonImporter(check);

    EXPECT_EQ("2.0", check.jsonrpc);
    ASSERT_TRUE(check.id.has_value());
    ASSERT_TRUE(std::holds_alternative<long>(check.id.value()));
    EXPECT_EQ(101, std::get<long>(check.id.value()));
    ASSERT_FALSE(check.method.has_value());
    EXPECT_FALSE(check.params.has_value());
    EXPECT_TRUE(check.result.has_value());
    EXPECT_FALSE(check.error.has_value());
}

TEST(TransportTest, sendError)
{
    std::istringstream        input;
    std::ostringstream        output;

    Transport           transport(input, output);

    // Send a discovery request.
    transport.sendError<NoData>(102, 22, "Sound of music", NoData{}, "Test", "Test", "Test");

    std::string     result = output.str();
    // The output should be more than just one character. Because it has at least a new line.
    ASSERT_GT(result.size(), 1);
    // The last character is a new line character.
    EXPECT_EQ('\n', result.back());
    // There are no other new line characters on the line.
    auto find = result.find('\n');
    EXPECT_EQ(result.size() - 1, find);


    JsonRPCInput    check;
    result >> ThorsAnvil::Serialize::jsonImporter(check);

    EXPECT_EQ("2.0", check.jsonrpc);
    ASSERT_TRUE(check.id.has_value());
    ASSERT_TRUE(std::holds_alternative<long>(check.id.value()));
    EXPECT_EQ(102, std::get<long>(check.id.value()));
    ASSERT_FALSE(check.method.has_value());
    EXPECT_FALSE(check.params.has_value());
    EXPECT_FALSE(check.result.has_value());
    EXPECT_TRUE(check.error.has_value());

    Error<std::optional<NoData>>   error;
    check.error.value().getView() >> ThorsAnvil::Serialize::jsonImporter(error);
    EXPECT_EQ(22, error.code);
    EXPECT_EQ("Sound of music", error.message);
    EXPECT_TRUE(error.data.has_value());
}

TEST(TransportTest, RoundTripSimplelyWorking)
{
    ThorsLogLevelSet(9);
    std::stringstream   input;
    std::ostringstream  output;
    bool                calledBack = false;
    int                 error = 0;
    Transport           transport(input, output, [&error](SerializableId const&, int code){error = code;});

    // Send a discovery request.
    long id = transport.sendRequest<Json::PromptList>(Json::PaginatedRequestParams{}, [&calledBack](Json::ListPromptsResultDecode const&){
            calledBack = true;
    });

    input << R"({"jsonrpc":"2.0","id":)" << id << R"(,"result":{"prompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{}}})" << "\n";
    JsonRPCInput response;
    transport.getRequestOrNotification(response);


    EXPECT_TRUE(calledBack);
    EXPECT_EQ(0, error);
}

TEST(TransportTest, RoundTripWithInvalidJLine)
{
    std::stringstream   input;
    std::ostringstream  output;
    bool                calledBack = false;
    int                 error = 0;
    Transport           transport(input, output, [&error](SerializableId const&, int code){error = code;});

    // Send a discovery request.
    long id = transport.sendRequest<Json::PromptList>(Json::PaginatedRequestParams{}, [&](Json::ListPromptsResultDecode const&){
            calledBack = true;
    });

    // Note there is no new line between the objects. This is invalid.
    // There must only be one object per line.
    // Anything else is a Parsing Error. Note: Both JsonRPC are valid for this test
    input << R"({"jsonrpc":"2.0","id":)" << id << R"(,"result":{"prompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{}}})";
    input << R"({"jsonrpc":"2.0","id":)" << id << R"(,"result":{"prompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{}}})";
    JsonRPCInput response;
    transport.getRequestOrNotification(response);


    EXPECT_FALSE(calledBack);
    EXPECT_EQ(-32700, error);
}

TEST(TransportTest, RoundTripWithInvalidJson)
{
    std::stringstream   input;
    std::ostringstream  output;
    bool                calledBack = false;
    int                 error = 0;
    Transport           transport(input, output, [&error](SerializableId const&, int code){error = code;});

    // Send a discovery request.
    long id = transport.sendRequest<Json::PromptList>(Json::PaginatedRequestParams{}, [&](Json::ListPromptsResultDecode const&){
            calledBack = true;
    });

    input << R"({"jsonrpc":"2.0","id":)" << id << R"(,"result":{"prompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{ }})";
    // Invalid JSON                                                                                                                                              ^ Missing closing brace.
    JsonRPCInput response;
    transport.getRequestOrNotification(response);


    EXPECT_FALSE(calledBack);
    EXPECT_EQ(-32700, error);
}

TEST(TransportTest, RoundTripWithInvalidRPCStrictParsing)
{
    std::stringstream   input;
    std::ostringstream  output;
    bool                calledBack = false;
    int                 error = 0;
    Transport           transport(input, output, [&error](SerializableId const&, int code){error = code;});

    // Send a discovery request.
    long id = transport.sendRequest<Json::PromptList>(Json::PaginatedRequestParams{}, [&](Json::ListPromptsResultDecode const&){
            calledBack = true;
    });

    // Valid JSON. But has an extra field Bob. This should result in parsing fail.
    input << R"({"jsonrpc":"2.0","Bob":12,"id":)" << id << R"(,"result":{"prompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{}}})";

    JsonRPCInput response;
    transport.getRequestOrNotification(response);


    EXPECT_FALSE(calledBack);
    EXPECT_EQ(-32700, error);
}

TEST(TransportTest, RoundTripWithInvalidRPCObjectBadRPC)
{
    std::stringstream   input;
    std::ostringstream  output;
    bool                calledBack = false;
    int                 error = 0;
    Transport           transport(input, output, [&error](SerializableId const&, int code){error = code;});

    // Send a discovery request.
    long id = transport.sendRequest<Json::PromptList>(Json::PaginatedRequestParams{}, [&](Json::ListPromptsResultDecode const&){
            calledBack = true;
    });

    // jsonrpc => 1.0 only 2.0 accepted.
    input << R"({"jsonrpc":"1.0","id":)" << id << R"(,"result":{"prompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{}}})";

    JsonRPCInput response;
    transport.getRequestOrNotification(response);


    EXPECT_FALSE(calledBack);
    EXPECT_EQ(-32600, error);
}

TEST(TransportTest, RoundTripWithInvalidRPCObjectResultWithMethod)
{
    std::stringstream   input;
    std::ostringstream  output;
    bool                calledBack = false;
    int                 error = 0;
    Transport           transport(input, output, [&error](SerializableId const&, int code){error = code;});

    // Send a discovery request.
    long id = transport.sendRequest<Json::PromptList>(Json::PaginatedRequestParams{}, [&](Json::ListPromptsResultDecode const&){
            calledBack = true;
    });

    // Result object should not have a method
    input << R"({"jsonrpc":"2.0","id":)" << id << R"(,"result":{"prompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{}},"method":"shouldnothavethis"})";

    JsonRPCInput response;
    transport.getRequestOrNotification(response);


    EXPECT_FALSE(calledBack);
    EXPECT_EQ(-32600, error);
}

TEST(TransportTest, RoundTripWithInvalidRPCObjectNoDataFields)
{
    std::stringstream   input;
    std::ostringstream  output;
    bool                calledBack = false;
    int                 error = 0;
    Transport           transport(input, output, [&error](SerializableId const&, int code){error = code;});

    // Send a discovery request.
    long id = transport.sendRequest<Json::PromptList>(Json::PaginatedRequestParams{}, [&](Json::ListPromptsResultDecode const&){
            calledBack = true;
    });

    // jsonrpc object must have one of params/result/error
    input << R"({"jsonrpc":"2.0","id":)" << id << R"(})";

    JsonRPCInput response;
    transport.getRequestOrNotification(response);


    EXPECT_FALSE(calledBack);
    EXPECT_EQ(-32600, error);
}

TEST(TransportTest, RoundTripWithInvalidRPCObjectResultAndError)
{
    std::stringstream   input;
    std::ostringstream  output;
    bool                calledBack = false;
    int                 error = 0;
    Transport           transport(input, output, [&error](SerializableId const&, int code){error = code;});

    // Send a discovery request.
    long id = transport.sendRequest<Json::PromptList>(Json::PaginatedRequestParams{}, [&](Json::ListPromptsResultDecode const&){
            calledBack = true;
    });

    // jsonrpc object must have one of params/result/error here we have two.
    input << R"({"jsonrpc":"2.0","id":)" << id << R"(,"result":{"prompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{}},"error":{}})";

    JsonRPCInput response;
    transport.getRequestOrNotification(response);


    EXPECT_FALSE(calledBack);
    EXPECT_EQ(-32600, error);
}

TEST(TransportTest, RoundTripWithInvalidRPCObjectResultAndParam)
{
    std::stringstream   input;
    std::ostringstream  output;
    bool                calledBack = false;
    int                 error = 0;
    Transport           transport(input, output, [&error](SerializableId const&, int code){error = code;});

    // Send a discovery request.
    long id = transport.sendRequest<Json::PromptList>(Json::PaginatedRequestParams{}, [&](Json::ListPromptsResultDecode const&){
            calledBack = true;
    });

    // jsonrpc object must have one of params/result/error here we have two.
    input << R"({"jsonrpc":"2.0","id":)" << id << R"(,"result":{"prompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{}},"params":{}})";

    JsonRPCInput response;
    transport.getRequestOrNotification(response);


    EXPECT_FALSE(calledBack);
    EXPECT_EQ(-32600, error);
}

TEST(TransportTest, RoundTripUnexpecteedResultType)
{
    std::stringstream   input;
    std::ostringstream  output;
    bool                calledBack = false;
    int                 error = 0;
    Transport           transport(input, output, [&error](SerializableId const&, int code){error = code;});

    // Send a discovery request.
    long id = transport.sendRequest<Json::PromptList>(Json::PaginatedRequestParams{}, [&](Json::ListPromptsResultDecode const&){
            calledBack = true;
    });

    // The sendRequest() call above. Sets up a callback that expects "Json::ListPromptsResultDecode" in the result object.
    // Note: The 'Json::ListPromptsResultDecode' does not have a member "Notprompts" so it should fail trying to decode this.
    input << R"({"jsonrpc":"2.0","id":)" << id << R"(,"result":{"Notprompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{}}})";

    JsonRPCInput response;
    transport.getRequestOrNotification(response);


    EXPECT_FALSE(calledBack);
    EXPECT_EQ(-32602, error);
}
TEST(TransportTest, RoundTripResultHandlerCausesException)
{
    std::stringstream   input;
    std::ostringstream  output;
    bool                calledBack = false;
    int                 error = 0;
    Transport           transport(input, output, [&error](SerializableId const&, int code){error = code;});

    // Send a discovery request.
    long id = transport.sendRequest<Json::PromptList>(Json::PaginatedRequestParams{}, [&](Json::ListPromptsResultDecode const&){
            calledBack = true;
            throw int{5};
    });

    // The sendRequest() call above. Sets up a callback that expects "Json::ListPromptsResultDecode" in the result object.
    // Note: The 'Json::ListPromptsResultDecode' does not have a member "Notprompts" so it should fail trying to decode this.
    input << R"({"jsonrpc":"2.0","id":)" << id << R"(,"result":{"prompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{}}})";

    JsonRPCInput response;
    transport.getRequestOrNotification(response);


    EXPECT_TRUE(calledBack);
    EXPECT_EQ(-32603, error);
}

