#include <gtest/gtest.h>
#include "ThorSerialize/JsonThor.h"
#include "JsonRPC.h"
#include "ActionPrompt.h"
#include "Transport.h"
#include <sstream>

using namespace ThorsAnvil::Nisse::MCP;

TEST(TransportTest, SendRequest)
{
    std::istringstream        input;
    std::ostringstream        output;

    Transport           transport(input, output);

    // Send a discovery request.
    transport.sendRequest<Action::PromptList>(Data::PaginatedRequestParams{}, [](Data::ListPromptsResultDecode&&){});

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
    transport.sendNotification<Action::PromptListChangedNotification>(Data::NotificationParams{});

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
    transport.sendResponse(101, Data::ListPromptsResult{});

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
    transport.sendError(102, ErrorOut<NoData>{22, "Sound of music", NoData{}}, "Test", "Test", "Test");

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

    ErrorIn<NoData>   errorOut;
    check.error.value().getView() >> ThorsAnvil::Serialize::jsonImporter(errorOut);
    EXPECT_EQ(22, errorOut.code);
    EXPECT_EQ("Sound of music", errorOut.message);
    EXPECT_TRUE(errorOut.data.has_value());
}

TEST(TransportTest, RoundTripSimplelyWorking)
{
    std::stringstream   input;
    std::ostringstream  output;
    bool                calledBack = false;
    int                 error = 0;
    Transport           transport(input, output, [&error](OptSerializableId const&, int code){error = code;});


    // Send a discovery request.
    Data::RequestId id = transport.sendRequest<Action::PromptList>(Data::PaginatedRequestParams{}, [&calledBack](Data::ListPromptsResultDecode&&){
            calledBack = true;
    });

    input << R"({"jsonrpc":"2.0","id":)" << id << R"(,"result":{"prompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{}}})" << "\n";
    JsonRPCInput response;
    bool check = transport.getRequestOrNotification(response);
    EXPECT_FALSE(check);


    EXPECT_TRUE(calledBack);
    EXPECT_EQ(0, error);
}

TEST(TransportTest, RoundTripWithInvalidJLine)
{
    std::stringstream   input;
    std::ostringstream  output;
    bool                calledBack = false;
    int                 error = 0;
    Transport           transport(input, output, [&error](OptSerializableId const&, int code){error = code;});

    // Send a discovery request.
    Data::RequestId id = transport.sendRequest<Action::PromptList>(Data::PaginatedRequestParams{}, [&](Data::ListPromptsResultDecode&&){
            calledBack = true;
    });

    // Note there is no new line between the objects. This is invalid.
    // There must only be one object per line.
    // Anything else is a Parsing Error. Note: Both JsonRPC are valid for this test
    input << R"({"jsonrpc":"2.0","id":)" << id << R"(,"result":{"prompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{}}})";
    input << R"({"jsonrpc":"2.0","id":)" << id << R"(,"result":{"prompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{}}})";
    JsonRPCInput response;
    bool check = transport.getRequestOrNotification(response);
    EXPECT_FALSE(check);


    EXPECT_FALSE(calledBack);
    EXPECT_EQ(-32700, error);
}

TEST(TransportTest, RoundTripWithInvalidJson)
{
    std::stringstream   input;
    std::ostringstream  output;
    bool                calledBack = false;
    int                 error = 0;
    Transport           transport(input, output, [&error](OptSerializableId const&, int code){error = code;});

    // Send a discovery request.
    Data::RequestId id = transport.sendRequest<Action::PromptList>(Data::PaginatedRequestParams{}, [&](Data::ListPromptsResultDecode&&){
            calledBack = true;
    });

    input << R"({"jsonrpc":"2.0","id":)" << id << R"(,"result":{"prompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{ }})";
    // Invalid JSON                                                                                                                                              ^ Missing closing brace.
    JsonRPCInput response;
    bool check = transport.getRequestOrNotification(response);
    EXPECT_FALSE(check);


    EXPECT_FALSE(calledBack);
    EXPECT_EQ(-32700, error);
}

TEST(TransportTest, RoundTripWithInvalidRPCStrictParsing)
{
    std::stringstream   input;
    std::ostringstream  output;
    bool                calledBack = false;
    int                 error = 0;
    Transport           transport(input, output, [&error](OptSerializableId const&, int code){error = code;});

    // Send a discovery request.
    Data::RequestId id = transport.sendRequest<Action::PromptList>(Data::PaginatedRequestParams{}, [&](Data::ListPromptsResultDecode&&){
            calledBack = true;
    });

    // Valid JSON. But has an extra field Bob. This should result in parsing fail.
    input << R"({"jsonrpc":"2.0","Bob":12,"id":)" << id << R"(,"result":{"prompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{}}})";

    JsonRPCInput response;
    bool check = transport.getRequestOrNotification(response);
    EXPECT_FALSE(check);


    EXPECT_FALSE(calledBack);
    EXPECT_EQ(-32700, error);
}

TEST(TransportTest, RoundTripWithInvalidRPCObjectBadRPC)
{
    std::stringstream   input;
    std::ostringstream  output;
    bool                calledBack = false;
    int                 error = 0;
    Transport           transport(input, output, [&error](OptSerializableId const&, int code){error = code;});

    // Send a discovery request.
    Data::RequestId id = transport.sendRequest<Action::PromptList>(Data::PaginatedRequestParams{}, [&](Data::ListPromptsResultDecode&&){
            calledBack = true;
    });

    // jsonrpc => 1.0 only 2.0 accepted.
    input << R"({"jsonrpc":"1.0","id":)" << id << R"(,"result":{"prompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{}}})";

    JsonRPCInput response;
    bool check = transport.getRequestOrNotification(response);
    EXPECT_FALSE(check);


    EXPECT_FALSE(calledBack);
    EXPECT_EQ(-32600, error);
}

TEST(TransportTest, RoundTripWithInvalidRPCObjectResultWithMethod)
{
    std::stringstream   input;
    std::ostringstream  output;
    bool                calledBack = false;
    int                 error = 0;
    Transport           transport(input, output, [&error](OptSerializableId const&, int code){error = code;});

    // Send a discovery request.
    Data::RequestId id = transport.sendRequest<Action::PromptList>(Data::PaginatedRequestParams{}, [&](Data::ListPromptsResultDecode&&){
            calledBack = true;
    });

    // Result object should not have a method
    input << R"({"jsonrpc":"2.0","id":)" << id << R"(,"result":{"prompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{}},"method":"shouldnothavethis"})";

    JsonRPCInput response;
    bool check = transport.getRequestOrNotification(response);
    EXPECT_FALSE(check);


    EXPECT_FALSE(calledBack);
    EXPECT_EQ(-32600, error);
}

TEST(TransportTest, RoundTripWithInvalidRPCObjectNoDataFields)
{
    std::stringstream   input;
    std::ostringstream  output;
    bool                calledBack = false;
    int                 error = 0;
    Transport           transport(input, output, [&error](OptSerializableId const&, int code){error = code;});

    // Send a discovery request.
    Data::RequestId id = transport.sendRequest<Action::PromptList>(Data::PaginatedRequestParams{}, [&](Data::ListPromptsResultDecode&&){
            calledBack = true;
    });

    // jsonrpc object must have one of params/result/error
    input << R"({"jsonrpc":"2.0","id":)" << id << R"(})";

    JsonRPCInput response;
    bool check = transport.getRequestOrNotification(response);
    EXPECT_FALSE(check);


    EXPECT_FALSE(calledBack);
    EXPECT_EQ(-32600, error);
}

TEST(TransportTest, RoundTripWithInvalidRPCObjectResultAndError)
{
    std::stringstream   input;
    std::ostringstream  output;
    bool                calledBack = false;
    int                 error = 0;
    Transport           transport(input, output, [&error](OptSerializableId const&, int code){error = code;});

    // Send a discovery request.
    Data::RequestId id = transport.sendRequest<Action::PromptList>(Data::PaginatedRequestParams{}, [&](Data::ListPromptsResultDecode&&){
            calledBack = true;
    });

    // jsonrpc object must have one of params/result/error here we have two.
    input << R"({"jsonrpc":"2.0","id":)" << id << R"(,"result":{"prompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{}},"error":{}})";

    JsonRPCInput response;
    bool check = transport.getRequestOrNotification(response);
    EXPECT_FALSE(check);


    EXPECT_FALSE(calledBack);
    EXPECT_EQ(-32600, error);
}

TEST(TransportTest, RoundTripWithInvalidRPCObjectResultAndParam)
{
    std::stringstream   input;
    std::ostringstream  output;
    bool                calledBack = false;
    int                 error = 0;
    Transport           transport(input, output, [&error](OptSerializableId const&, int code){error = code;});

    // Send a discovery request.
    Data::RequestId id = transport.sendRequest<Action::PromptList>(Data::PaginatedRequestParams{}, [&](Data::ListPromptsResultDecode&&){
            calledBack = true;
    });

    // jsonrpc object must have one of params/result/error here we have two.
    input << R"({"jsonrpc":"2.0","id":)" << id << R"(,"result":{"prompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{}},"params":{}})";

    JsonRPCInput response;
    bool check = transport.getRequestOrNotification(response);
    EXPECT_FALSE(check);


    EXPECT_FALSE(calledBack);
    EXPECT_EQ(-32600, error);
}

TEST(TransportTest, RoundTripUnexpecteedResultType)
{
    std::stringstream   input;
    std::ostringstream  output;
    bool                calledBack = false;
    int                 error = 0;
    Transport           transport(input, output, [&error](OptSerializableId const&, int code){error = code;});

    // Send a discovery request.
    Data::RequestId id = transport.sendRequest<Action::PromptList>(Data::PaginatedRequestParams{}, [&](Data::ListPromptsResultDecode&&){
            calledBack = true;
    });

    // The sendRequest() call above. Sets up a callback that expects "Data::ListPromptsResultDecode" in the result object.
    // Note: The 'Data::ListPromptsResultDecode' does not have a member "Notprompts" so it should fail trying to decode this.
    input << R"({"jsonrpc":"2.0","id":)" << id << R"(,"result":{"Notprompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{}}})";

    JsonRPCInput response;
    bool check = transport.getRequestOrNotification(response);
    EXPECT_FALSE(check);


    EXPECT_FALSE(calledBack);
    EXPECT_EQ(-32602, error);
}

TEST(TransportTest, RoundTripResultHandlerCausesException)
{
    std::stringstream   input;
    std::ostringstream  output;
    bool                calledBack = false;
    int                 error = 0;
    Transport           transport(input, output, [&error](OptSerializableId const&, int code){error = code;});

    // Send a discovery request.
    Data::RequestId id = transport.sendRequest<Action::PromptList>(Data::PaginatedRequestParams{}, [&](Data::ListPromptsResultDecode&&){
            calledBack = true;
            throw int{5};
    });

    // The sendRequest() call above. Sets up a callback that expects "Data::ListPromptsResultDecode" in the result object.
    // Note: The 'Data::ListPromptsResultDecode' does not have a member "Notprompts" so it should fail trying to decode this.
    input << R"({"jsonrpc":"2.0","id":)" << id << R"(,"result":{"prompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{}}})";

    JsonRPCInput response;
    bool check = transport.getRequestOrNotification(response);
    EXPECT_FALSE(check);


    EXPECT_TRUE(calledBack);
    EXPECT_EQ(-32603, error);
}

TEST(TransportTest, RoundTripResultHandlerCausesExceptionRuntime)
{
    std::stringstream   input;
    std::ostringstream  output;
    bool                calledBack = false;
    int                 error = 0;
    Transport           transport(input, output, [&error](OptSerializableId const&, int code){error = code;});

    // Send a discovery request.
    Data::RequestId id = transport.sendRequest<Action::PromptList>(Data::PaginatedRequestParams{}, [&](Data::ListPromptsResultDecode&&){
            calledBack = true;
            throw std::runtime_error("Error");
    });

    // The sendRequest() call above. Sets up a callback that expects "Data::ListPromptsResultDecode" in the result object.
    // Note: The 'Data::ListPromptsResultDecode' does not have a member "Notprompts" so it should fail trying to decode this.
    input << R"({"jsonrpc":"2.0","id":)" << id << R"(,"result":{"prompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{}}})";

    JsonRPCInput response;
    bool check = transport.getRequestOrNotification(response);
    EXPECT_FALSE(check);


    EXPECT_TRUE(calledBack);
    EXPECT_EQ(-32603, error);
}

TEST(TransportTest, RoundTripResultHaveAnId)
{
    std::stringstream   input;
    std::ostringstream  output;
    bool                calledBack = false;
    int                 error = 0;
    Transport           transport(input, output, [&error](OptSerializableId const&, int code){error = code;});

    // Send a discovery request.
    Data::RequestId id = transport.sendRequest<Action::PromptList>(Data::PaginatedRequestParams{}, [&](Data::ListPromptsResultDecode&&){
            calledBack = true;
            throw int{5};
    });

    // Note missing ID field.
    input << R"({"jsonrpc":"2.0","result":{"prompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{}}})";

    JsonRPCInput response;
    bool check = transport.getRequestOrNotification(response);
    EXPECT_FALSE(check);


    EXPECT_FALSE(calledBack);
    EXPECT_EQ(-32600, error);
}

TEST(TransportTest, RoundTripResultIdMustBeInteger)
{
    std::stringstream   input;
    std::ostringstream  output;
    bool                calledBack = false;
    int                 error = 0;
    Transport           transport(input, output, [&error](OptSerializableId const&, int code){error = code;});

    // Send a discovery request.
    Data::RequestId id = transport.sendRequest<Action::PromptList>(Data::PaginatedRequestParams{}, [&](Data::ListPromptsResultDecode&&){
            calledBack = true;
            throw int{5};
    });

    // Technically JsonRPC allows strings in the id field.
    // This Transport only send id with long so the response should also be a long.
    // A string means that the server is not sending back the id field we sent to it.
    input << R"({"jsonrpc":"2.0","id":")" << id << R"(","result":{"prompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{}}})";

    JsonRPCInput response;
    bool check = transport.getRequestOrNotification(response);
    EXPECT_FALSE(check);


    EXPECT_FALSE(calledBack);
    EXPECT_EQ(-32600, error);
}

TEST(TransportTest, RoundTripInvalidIdThatDoesNotMatchARequest)
{
    std::stringstream   input;
    std::ostringstream  output;
    bool                calledBack = false;
    int                 error = 0;
    Transport           transport(input, output, [&error](OptSerializableId const&, int code){error = code;});

    // Send a discovery request.
    Data::RequestId id = transport.sendRequest<Action::PromptList>(Data::PaginatedRequestParams{}, [&calledBack](Data::ListPromptsResultDecode&&){
            calledBack = true;
    });

    // Invalid ID causes issues.
    // This is logged but ignored.
    input << R"({"jsonrpc":"2.0","id":)" << (std::get<long>(id) + 1) << R"(,"result":{"prompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{}}})" << "\n";
    JsonRPCInput response;
    bool check = transport.getRequestOrNotification(response);
    EXPECT_FALSE(check);


    EXPECT_FALSE(calledBack);
    EXPECT_EQ(0, error);
}

TEST(TransportTest, RequestNotificationReturnsTrue)
{
    std::stringstream   input;
    std::ostringstream  output;
    Transport           transport(input, output);

    input << R"({"jsonrpc":"2.0","id":1,"method":"install","params":{}})";
    JsonRPCInput response;
    bool check = transport.getRequestOrNotification(response);
    EXPECT_TRUE(check);
}


