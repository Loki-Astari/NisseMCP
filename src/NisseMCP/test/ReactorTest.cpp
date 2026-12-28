#include <gtest/gtest.h>
#include <condition_variable>
#include <mutex>
#include <sstream>
#include <thread>
#include "Reactor.h"
#include "ThorSerialize/Traits.h"
#include "ThorsSocket/SocketStream.h"
#include "ThorsSocket/SocketUtil.h"



using namespace ThorsAnvil::Nisse::MCP;

enum State {Init, Running, Done};

TEST(ReactorTest, CheckRunning)
{
#ifdef __WINNT__
    GTEST_SKIP();
#endif
    // std::stringstream       input{R"({"jsonrpc":"2.0","id":1,"result":{"prompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{}}})"};
    ThorsAnvil::ThorsSocket::SocketStream  input{ThorsAnvil::ThorsSocket::PipeInfo{}};
    ASSERT_TRUE(input.good());
    std::stringstream       output;
    Transport               transport{input, output};

    State                   state{Init};
    Reactor                 reactor{transport};
    std::mutex              lock;
    std::unique_lock        guard{lock};
    std::condition_variable cv;

    ASSERT_FALSE(reactor.isRunning());

    std::thread  run([&](){
            {
                std::unique_lock         guard{lock};
                state = Running;
                cv.notify_all();
            }
            ASSERT_FALSE(reactor.isRunning());
            reactor.run();
            ASSERT_FALSE(reactor.isRunning());
            {
                std::unique_lock         guard{lock};
                state = Done;
                cv.notify_all();
            }
    });
    input.close();

    cv.wait(guard, [&state](){return state == Done;});
    ASSERT_FALSE(reactor.isRunning());
    run.join();
}

TEST(ReactorTest, RequestWithNoMethod)
{
    std::stringstream       input{R"({"jsonrpc":"2.0","id":1,"params":{}})"};
    std::stringstream       output;
    int                     error = 0;
    Transport               transport{input, output, [&](OptSerializableId const&, int code){error = code;}};
    Reactor                 reactor{transport};

    reactor.run();
    EXPECT_EQ(-32600, error);
}

TEST(ReactorTest, RequestWithMethodUsingRPCPrefix)
{
    std::stringstream       input{R"({"jsonrpc":"2.0","id":1,"method":"rpc.quickwin","params":{}})"};
    std::stringstream       output;
    int                     error = 0;
    Transport               transport{input, output, [&](OptSerializableId const&, int code){error = code;}};
    Reactor                 reactor{transport};

    reactor.run();
    EXPECT_EQ(-32600, error);
}

TEST(ReactorTest, RequestWithMethodThatHasNoAction)
{
    std::stringstream       input{R"({"jsonrpc":"2.0","id":1,"method":"quickwin","params":{}})"};
    std::stringstream       output;
    int                     error = 0;
    Transport               transport{input, output, [&](OptSerializableId const&, int code){error = code;}};
    Reactor                 reactor{transport};

    reactor.run();
    EXPECT_EQ(-32601, error);
}

struct TestRequest
{
};
struct TestResponse
{
};
struct TestResponseClient
{
};

struct TestAction
{
    static std::string const& method() {static std::string const v = "quickwin";return v;}
    using Request           = TestRequest;
    using Response          = TestResponse;
    using ClientResponse    = TestResponseClient;
};
struct TestError
{
    std::string     message;
};


ThorsAnvil_MakeTrait(TestRequest);
ThorsAnvil_MakeTrait(TestResponse);
ThorsAnvil_MakeTrait(TestResponseClient);
ThorsAnvil_MakeTrait(TestError, message);

TEST(ReactorTest, RequestWithMethodAndHandler)
{
    std::stringstream       input{R"({"jsonrpc":"2.0","id":1,"method":"quickwin","params":{}})"};
    std::stringstream       output;
    int                     error = 0;
    Transport               transport{input, output, [&](OptSerializableId const&, int code){error = code;}};
    Reactor                 reactor{transport};
    bool                    called{false};
    reactor.addAction<TestAction>([&called](TestRequest&& /*param*/, ActionTransport<TestAction>& transport){
        called = true;
        transport.sendResponse(TestResponse{});
    });


    reactor.run();
    EXPECT_EQ(0, error);
    EXPECT_TRUE(called);
}

TEST(ReactorTest, RequestWithMethodAndException)
{
    std::stringstream       input{R"({"jsonrpc":"2.0","id":1,"method":"quickwin","params":{}})"};
    std::stringstream       output;
    int                     error = 0;
    Transport               transport{input, output, [&](OptSerializableId const&, int code){error = code;}};
    Reactor                 reactor{transport};
    bool                    called{false};
    reactor.addAction<TestAction>([&called](TestRequest&& /*param*/, ActionTransport<TestAction>& /*transport*/){
        called = true;
        throw int{14};
    });


    reactor.run();
    EXPECT_EQ(-32603, error);
    EXPECT_TRUE(called);
}
TEST(ReactorTest, RequestWithMethodAndExceptionRuntimeError)
{
    std::stringstream       input{R"({"jsonrpc":"2.0","id":1,"method":"quickwin","params":{}})"};
    std::stringstream       output;
    int                     error = 0;
    Transport               transport{input, output, [&](OptSerializableId const&, int code){error = code;}};
    Reactor                 reactor{transport};
    bool                    called{false};
    reactor.addAction<TestAction>([&called](TestRequest&& /*param*/, ActionTransport<TestAction>& /*transport*/){
        called = true;
        throw std::runtime_error("Testing");
    });


    reactor.run();
    EXPECT_EQ(-32603, error);
    EXPECT_TRUE(called);
}
TEST(ReactorTest, RequestWithMethodBadParameters)
{
    std::stringstream       input{R"({"jsonrpc":"2.0","id":1,"method":"quickwin","params":{"Stage":12}})"};
    std::stringstream       output;
    int                     error = 0;
    Transport               transport{input, output, [&](OptSerializableId const&, int code){error = code;}};
    Reactor                 reactor{transport};
    bool                    called{false};
    reactor.addAction<TestAction>([&called](TestRequest&& /*param*/, ActionTransport<TestAction>& /*transport*/){
        called = true;
    });


    reactor.run();
    EXPECT_EQ(-32602, error);
    EXPECT_FALSE(called);
}

TEST(ReactorTest, RequestWithMethodAndHandlerSendError)
{
    std::stringstream       input{R"({"jsonrpc":"2.0","id":1,"method":"quickwin","params":{}})"};
    std::stringstream       output;
    int                     error = 0;
    Transport               transport{input, output, [&](OptSerializableId const&, int code){error = code;}};
    Reactor                 reactor{transport};
    bool                    called{false};
    reactor.addAction<TestAction>([&called](TestRequest&& /*param*/, ActionTransport<TestAction>& transport){
        called = true;
        transport.sendError(ErrorOut<TestError>{32, "Messed Up", TestError{"Tooling"}});
    });


    reactor.run();
    EXPECT_EQ(32, error);
    EXPECT_TRUE(called);

    // std::cerr << "O >" << output.str() << "<\n";
    EXPECT_EQ(R"({"jsonrpc":"2.0","id":1,"error":{"code":32,"message":"Messed Up","data":{"message":"Tooling"}}})" "\n", output.str());
}

TEST(ReactorTest, RequestWithMethodAndHandlerSendResponse)
{
    std::stringstream       input{R"({"jsonrpc":"2.0","id":1,"method":"quickwin","params":{}})"};
    std::stringstream       output;
    int                     error = 0;
    Transport               transport{input, output, [&](OptSerializableId const&, int code){error = code;}};
    Reactor                 reactor{transport};
    bool                    called{false};
    reactor.addAction<TestAction>([&called](TestRequest&& /*param*/, ActionTransport<TestAction>& transport){
        called = true;
        transport.sendResponse(TestResponse{});
    });


    reactor.run();
    EXPECT_EQ(0, error);
    EXPECT_TRUE(called);

    //std::cerr << "O >" << output.str() << "<\n";
    EXPECT_EQ(R"({"jsonrpc":"2.0","id":1,"result":{}})" "\n", output.str());
}

TEST(ReactorTest, NotificationWithMethodAndHandlerSendError)
{
    std::stringstream       input{R"({"jsonrpc":"2.0","method":"quickwin","params":{}})"};
    std::stringstream       output;
    int                     error = 0;
    Transport               transport{input, output, [&](OptSerializableId const&, int code){error = code;}};
    Reactor                 reactor{transport};
    bool                    called{false};
    reactor.addAction<TestAction>([&called](TestRequest&& /*param*/, ActionTransport<TestAction>& transport){
        called = true;
        // This should fail
        transport.sendError(ErrorOut<TestError>{32 , "Messed Up", TestError{"Tooling"}});
    });


    reactor.run();
    EXPECT_EQ(0, error);
    EXPECT_TRUE(called);

    EXPECT_EQ(R"()", output.str());
}

TEST(ReactorTest, NotificationWithMethodAndHandlerSendResponse)
{
    std::stringstream       input{R"({"jsonrpc":"2.0","method":"quickwin","params":{}})"};
    std::stringstream       output;
    int                     error = 0;
    Transport               transport{input, output, [&](OptSerializableId const&, int code){error = code;}};
    Reactor                 reactor{transport};
    bool                    called{false};
    reactor.addAction<TestAction>([&called](TestRequest&& /*param*/, ActionTransport<TestAction>& transport){
        called = true;
        transport.sendResponse(TestResponse{});
    });


    reactor.run();
    EXPECT_EQ(0, error);
    EXPECT_TRUE(called);

    EXPECT_EQ(R"()", output.str());
}

TEST(ReactorTest, RequestWithMethodAndHandlerSendResponseTwice)
{
    std::stringstream       input{R"({"jsonrpc":"2.0","id":1,"method":"quickwin","params":{}})"};
    std::stringstream       output;
    int                     error = 0;
    Transport               transport{input, output, [&](OptSerializableId const&, int code){error = code;}};
    Reactor                 reactor{transport};
    bool                    called{false};
    reactor.addAction<TestAction>([&called](TestRequest&& /*param*/, ActionTransport<TestAction>& transport){
        called = true;
        transport.sendResponse(TestResponse{});
        transport.sendResponse(TestResponse{});
    });


    reactor.run();
    EXPECT_EQ(0, error);
    EXPECT_TRUE(called);

    //std::cerr << "O >" << output.str() << "<\n";
    EXPECT_EQ(R"({"jsonrpc":"2.0","id":1,"result":{}})" "\n", output.str());
}
TEST(ReactorTest, RequestWithMethodAndHandlerSendResponseThenError)
{
    std::stringstream       input{R"({"jsonrpc":"2.0","id":1,"method":"quickwin","params":{}})"};
    std::stringstream       output;
    int                     error = 0;
    Transport               transport{input, output, [&](OptSerializableId const&, int code){error = code;}};
    Reactor                 reactor{transport};
    bool                    called{false};
    reactor.addAction<TestAction>([&called](TestRequest&& /*param*/, ActionTransport<TestAction>& transport){
        called = true;
        transport.sendResponse(TestResponse{});
        transport.sendError(ErrorOut<TestError>{101, "Bad Error", TestError{"Tooling"}});
    });


    reactor.run();
    EXPECT_EQ(0, error);
    EXPECT_TRUE(called);

    //std::cerr << "O >" << output.str() << "<\n";
    EXPECT_EQ(R"({"jsonrpc":"2.0","id":1,"result":{}})" "\n", output.str());
}

TEST(ReactorTest, RequestWithMethodAndHandlerSendErrorThenResponse)
{
    std::stringstream       input{R"({"jsonrpc":"2.0","id":1,"method":"quickwin","params":{}})"};
    std::stringstream       output;
    int                     error = 0;
    Transport               transport{input, output, [&](OptSerializableId const&, int code){error = code;}};
    Reactor                 reactor{transport};
    bool                    called{false};
    reactor.addAction<TestAction>([&called](TestRequest&& /*param*/, ActionTransport<TestAction>& transport){
        called = true;
        transport.sendError(ErrorOut<TestError>{32 , "Messed Up", TestError{"Tooling"}});
        transport.sendResponse(TestResponse{});
    });


    reactor.run();
    EXPECT_EQ(32, error);
    EXPECT_TRUE(called);

    // std::cerr << "O >" << output.str() << "<\n";
    EXPECT_EQ(R"({"jsonrpc":"2.0","id":1,"error":{"code":32,"message":"Messed Up","data":{"message":"Tooling"}}})" "\n", output.str());
}

TEST(ReactorTest, RequestWithMethodAndHandlerSendErrorTwice)
{
    std::stringstream       input{R"({"jsonrpc":"2.0","id":1,"method":"quickwin","params":{}})"};
    std::stringstream       output;
    int                     error = 0;
    Transport               transport{input, output, [&](OptSerializableId const&, int code){error = code;}};
    Reactor                 reactor{transport};
    bool                    called{false};
    reactor.addAction<TestAction>([&called](TestRequest&& /*param*/, ActionTransport<TestAction>& transport){
        called = true;
        transport.sendError(ErrorOut<TestError>{32 , "Messed Up", TestError{"Tooling"}});
        transport.sendError(ErrorOut<TestError>{32 , "Messed Up", TestError{"Tooling"}});
    });


    reactor.run();
    EXPECT_EQ(32, error);
    EXPECT_TRUE(called);

    // std::cerr << "O >" << output.str() << "<\n";
    EXPECT_EQ(R"({"jsonrpc":"2.0","id":1,"error":{"code":32,"message":"Messed Up","data":{"message":"Tooling"}}})" "\n", output.str());
}


