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
    transport.sendError<NoData>(102, 22, "Sound of music", NoData{});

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

TEST(TransportTest, RoundTrip)
{
    std::stringstream         input;
    std::ostringstream        output;

    Transport           transport(input, output);

    // Send a discovery request.
    bool calledBack = false;
    long id = transport.sendRequest<Json::PromptList>(Json::PaginatedRequestParams{}, [&](Json::ListPromptsResultDecode const&){
            calledBack = true;
    });

    input << R"({"jsonrpc":"2.0","id":)" << id << R"(,"result":{"prompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{}}})";
    JsonRPCInput response;
    transport.getRequestOrNotification(response);


    EXPECT_TRUE(calledBack);
}

