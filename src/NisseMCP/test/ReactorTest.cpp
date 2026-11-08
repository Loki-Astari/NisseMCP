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
    // std::stringstream       input{R"({"jsonrpc":"2.0","id":1,"result":{"prompts":[], "resultType":"complete","nextCursor":"1","cacheScope":"public","ttlMs":40,"_meta":{}}})"};
    ThorsAnvil::ThorsSocket::SocketStream  input{ThorsAnvil::ThorsSocket::PipeInfo{}};
    std::stringstream       output;
    Transport               transport{input, output};

    State                   state{Init};
    Reactor                 reactor{transport};
    std::mutex              lock;
    std::condition_variable cv;


    ASSERT_FALSE(reactor.isRunning());

    std::thread  run([&](){
            {
                std::unique_lock         locker{lock};
                state = Running;
                cv.notify_all();
            }

            ASSERT_FALSE(reactor.isRunning());
            reactor.run();
            ASSERT_FALSE(reactor.isRunning());
            {
                std::unique_lock         locker{lock};
                state = Done;
                cv.notify_all();
            }
    });
    std::unique_lock        locker{lock};
    cv.wait(locker, [&state](){return state != Init;});

    ASSERT_TRUE(reactor.isRunning());
    input.close();

    cv.wait(locker, [&state](){return state == Done;});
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
    ThorsLogLevelSet(9);
    std::stringstream       input{R"({"jsonrpc":"2.0","id":1,"method":"quickwin","params":{}})"};
    std::stringstream       output;
    int                     error = 0;
    Transport               transport{input, output, [&](OptSerializableId const&, int code){error = code;}};
    Reactor                 reactor{transport};

    reactor.run();
    EXPECT_EQ(-32601, error);
    ThorsLogLevelSet(0);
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
    static std::string constexpr method = "quickwin";
    using Request           = TestRequest;
    using Response          = TestResponse;
    using ClientResponse    = TestResponseClient;
};

ThorsAnvil_MakeTrait(TestRequest);
ThorsAnvil_MakeTrait(TestResponse);
ThorsAnvil_MakeTrait(TestResponseClient);

TEST(ReactorTest, RequestWithMethodAndHandler)
{
    ThorsLogLevelSet(9);
    std::stringstream       input{R"({"jsonrpc":"2.0","id":1,"method":"quickwin","params":{}})"};
    std::stringstream       output;
    int                     error = 0;
    Transport               transport{input, output, [&](OptSerializableId const&, int code){error = code;}};
    Reactor                 reactor{transport};
    bool                    called{false};
    reactor.addAction<TestAction>([&called](TestRequest&& /*param*/, ActionTransport<TestAction>& /*transport*/){
        called = true;
    });


    reactor.run();
    EXPECT_EQ(0, error);
    EXPECT_TRUE(called);
    ThorsLogLevelSet(0);
}

TEST(ReactorTest, RequestWithMethodAndException)
{
    ThorsLogLevelSet(9);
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
    ThorsLogLevelSet(0);
}
TEST(ReactorTest, RequestWithMethodBadParameters)
{
    ThorsLogLevelSet(9);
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
    ThorsLogLevelSet(0);
}
