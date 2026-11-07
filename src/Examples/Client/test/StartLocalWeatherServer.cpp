#include <gtest/gtest.h>
#include "ThorsSocket/SocketStream.h"


TEST(StartLocalWeatherServer, WeatherAppDiscover)
{
    ThorsAnvil::ThorsSocket::SocketStream  stream(ThorsAnvil::ThorsSocket::ExecutableFile{"../../../build/bin/Weather", {}});
    char message[] = R"json({"jsonrpc":"2.0","id":"discover","method":"server/discover","params":{"_meta":{"io.modelcontextprotocol/protocolVersion":"2026-07-28","io.modelcontextprotocol/clientInfo":{"name":"ExampleClient","version":"1.0.0"},"io.modelcontextprotocol/clientCapabilities":{}}}})json";
    stream << message << "\n" << std::flush;

    std::string result;
    std::getline(stream, result);

    std::size_t      findInstructions   = result.find(R"("instructions":"This server provides weather and resource utilities.")");
    std::size_t      findTTL            = result.find(R"("ttlMs":3600000)");
    std::size_t      findCacheScope     = result.find(R"("cacheScope":"public")");
    ASSERT_NE(std::string_view::npos, findInstructions);
    ASSERT_NE(std::string_view::npos, findTTL);
    ASSERT_NE(std::string_view::npos, findCacheScope);
}
