#include <gtest/gtest.h>
#include <cstddef>
#include <sstream>
#include "NisseMCP/Server.h"
#include "WeatherServer.h"

TEST(ServerStartTest, Discover)
{
    std::istringstream                      input{R"json({"jsonrpc":"2.0","id":"discover","method":"server/discover","params":{"_meta":{"io.modelcontextprotocol/protocolVersion":"2026-07-28","io.modelcontextprotocol/clientInfo":{"name":"ExampleClient","version":"1.0.0"},"io.modelcontextprotocol/clientCapabilities":{}}}})json"};
    std::ostringstream                      output;

    ThorsAnvil::Nisse::MCP::Transport       transport{input, output};
    WeatherServer                           server{transport};

    server.run();

    std::string      result             = output.str();
    std::cerr << "R>" << result << "<\n";
    std::size_t      findInstructions   = result.find(R"("instructions":"This server provides weather and resource utilities.")");
    std::size_t      findTTL            = result.find(R"("ttlMs":3600000)");
    std::size_t      findCacheScope     = result.find(R"("cacheScope":"public")");
    ASSERT_NE(std::string_view::npos, findInstructions);
    ASSERT_NE(std::string_view::npos, findTTL);
    ASSERT_NE(std::string_view::npos, findCacheScope);
}
TEST(ServerStartTest, PromptList)
{
    std::istringstream                      input{R"json({"jsonrpc":"2.0","id":"prompt-list","method":"prompts/list","params":{}})json"};
    std::ostringstream                      output;

    ThorsAnvil::Nisse::MCP::Transport       transport{input, output};
    WeatherServer                           server{transport};

    server.run();

    std::string      result             = output.str();
    std::cerr << "R>" << result << "<\n";
    std::size_t     findResultType      = result.find(R"("resultType":"complete")");
    std::size_t     findName            = result.find(R"("name":"plan-vacation")");
    std::size_t     findArgDuration     = result.find(R"("name":"duration","description":"days","required":false)");
    ASSERT_NE(std::string_view::npos, findResultType);
    ASSERT_NE(std::string_view::npos, findName);
    ASSERT_NE(std::string_view::npos, findArgDuration);
}
TEST(ServerStartTest, Prompt)
{
    std::istringstream                      input{R"json({"jsonrpc":"2.0","id":"prompt","method":"prompts/get","params":{"name":"plan-vacation","arguments":{"destination":"London","duration":"10","budget":"1500","interest":"high"}}})json"};
    std::ostringstream                      output;

    ThorsAnvil::Nisse::MCP::Transport       transport{input, output};
    WeatherServer                           server{transport};

    server.run();

    std::string      result             = output.str();
    std::cerr << "R>" << result << "<\n";
    std::size_t     findTextMessage     = result.find(R"("type":"text","text":"Some Text")");
    std::size_t     findAudioMessage    = result.find(R"("type":"audio","data":"Some Data","mimeType":"audio/hi")");
    std::size_t     findResourceLingM   = result.find(R"("type":"resource_link","uri":"http://resource.com/stuff","name":"fred","description":"fred thinks","mimeType":"text/url")");
    std::size_t     findResourceMessage = result.find(R"("type":"resource","resource":{"uri":"https://resource.com/other","mimeType":"text/other","text":"More text"})");

    ASSERT_NE(std::string_view::npos, findTextMessage);
    ASSERT_NE(std::string_view::npos, findAudioMessage);
    ASSERT_NE(std::string_view::npos, findResourceLingM);
    ASSERT_NE(std::string_view::npos, findResourceMessage);
}
