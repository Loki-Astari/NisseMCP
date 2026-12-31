#include <gtest/gtest.h>
#include "ServerTypeCompletion.h"
#include <iostream>

using namespace ThorsAnvil::Nisse::MCP;

TEST(ServerTypeCompletionTest, NoResponseOrErrorSent)
{
    std::stringstream           input;
    std::stringstream           output;
    Data::OptResultMetaObject   meta;
    Transport                   transport(input, output);

    {
        ActionTransport<Action::CompletionComplete>     action{transport, 1};
        ServerType::CompletionActionTransport           actionTransport{meta, action};

        // Just creating should do nothing.
        EXPECT_EQ("", output.str());
    }
    // But destroying it should result in a message:
    // For completion we send the empty response.
    EXPECT_EQ(R"({"jsonrpc":"2.0","id":1,"result":{"resultType":"complete","completion":{"values":[]}}})" "\n", output.str());
}
TEST(ServerTypeCompletionTest, SendNoValue)
{
    std::stringstream           input;
    std::stringstream           output;
    Data::OptResultMetaObject   meta;
    Transport                   transport(input, output);

    {
        ActionTransport<Action::CompletionComplete>     action{transport, 1};
        ServerType::CompletionActionTransport           actionTransport{meta, action};

        // Send an Empty array of values.
        actionTransport.sendResponse();
        // There should be some output
        EXPECT_NE("", output.str());
    }
    EXPECT_EQ(R"({"jsonrpc":"2.0","id":1,"result":{"resultType":"complete","completion":{"values":[]}}})" "\n", output.str());
}
TEST(ServerTypeCompletionTest, SendOneValueString)
{
    std::stringstream           input;
    std::stringstream           output;
    Data::OptResultMetaObject   meta;
    Transport                   transport(input, output);

    {
        ActionTransport<Action::CompletionComplete>     action{transport, 1};
        ServerType::CompletionActionTransport           actionTransport{meta, action};

        // Send an Empty array of values.
        using namespace std::string_literals;
        actionTransport.sendResponse("Value1"s);
        // There should be some output
        EXPECT_NE("", output.str());
    }
    EXPECT_EQ(R"({"jsonrpc":"2.0","id":1,"result":{"resultType":"complete","completion":{"values":["Value1"]}}})" "\n", output.str());
}
TEST(ServerTypeCompletionTest, SendOneValueStringView)
{
    std::stringstream           input;
    std::stringstream           output;
    Data::OptResultMetaObject   meta;
    Transport                   transport(input, output);

    {
        ActionTransport<Action::CompletionComplete>     action{transport, 1};
        ServerType::CompletionActionTransport           actionTransport{meta, action};

        // Send an Empty array of values.
        using namespace std::string_view_literals;
        actionTransport.sendResponse("Value1"sv);
        // There should be some output
        EXPECT_NE("", output.str());
    }
    EXPECT_EQ(R"({"jsonrpc":"2.0","id":1,"result":{"resultType":"complete","completion":{"values":["Value1"]}}})" "\n", output.str());
}
TEST(ServerTypeCompletionTest, SendOneValueCharArrya)
{
    std::stringstream           input;
    std::stringstream           output;
    Data::OptResultMetaObject   meta;
    Transport                   transport(input, output);

    {
        ActionTransport<Action::CompletionComplete>     action{transport, 1};
        ServerType::CompletionActionTransport           actionTransport{meta, action};

        // Send an Empty array of values.
        actionTransport.sendResponse("Value1");
        // There should be some output
        EXPECT_NE("", output.str());
    }
    EXPECT_EQ(R"({"jsonrpc":"2.0","id":1,"result":{"resultType":"complete","completion":{"values":["Value1"]}}})" "\n", output.str());
}
TEST(ServerTypeCompletionTest, SendMultipleValueString)
{
    std::stringstream           input;
    std::stringstream           output;
    Data::OptResultMetaObject   meta;
    Transport                   transport(input, output);

    {
        ActionTransport<Action::CompletionComplete>     action{transport, 1};
        ServerType::CompletionActionTransport           actionTransport{meta, action};

        // Send an Empty array of values.
        using namespace std::string_literals;
        actionTransport.sendResponse({"Value1"s, "Value2"s, "Value3"s});
        // There should be some output
        EXPECT_NE("", output.str());
    }
    EXPECT_EQ(R"({"jsonrpc":"2.0","id":1,"result":{"resultType":"complete","completion":{"values":["Value1","Value2","Value3"]}}})" "\n", output.str());
}
TEST(ServerTypeCompletionTest, SendMultipleValueStringView)
{
    std::stringstream           input;
    std::stringstream           output;
    Data::OptResultMetaObject   meta;
    Transport                   transport(input, output);

    {
        ActionTransport<Action::CompletionComplete>     action{transport, 1};
        ServerType::CompletionActionTransport           actionTransport{meta, action};

        // Send an Empty array of values.
        using namespace std::string_view_literals;
        actionTransport.sendResponse({"Value1"sv, "Value2"sv, "Value3"sv});
        // There should be some output
        EXPECT_NE("", output.str());
    }
    EXPECT_EQ(R"({"jsonrpc":"2.0","id":1,"result":{"resultType":"complete","completion":{"values":["Value1","Value2","Value3"]}}})" "\n", output.str());
}
TEST(ServerTypeCompletionTest, SendMultipleValueCharArrya)
{
    std::stringstream           input;
    std::stringstream           output;
    Data::OptResultMetaObject   meta;
    Transport                   transport(input, output);

    {
        ActionTransport<Action::CompletionComplete>     action{transport, 1};
        ServerType::CompletionActionTransport           actionTransport{meta, action};

        // Send an Empty array of values.
        actionTransport.sendResponse({"Value1", "Value2", "Value3"});
        // There should be some output
        EXPECT_NE("", output.str());
    }
    EXPECT_EQ(R"({"jsonrpc":"2.0","id":1,"result":{"resultType":"complete","completion":{"values":["Value1","Value2","Value3"]}}})" "\n", output.str());
}

