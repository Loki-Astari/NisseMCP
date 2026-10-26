#include <gtest/gtest.h>
#include "NisseMCP/Client.h"
#include "NisseMCP/NisseMCP.h"
#include "NisseMCP/JsonDiscovery.h"

using namespace ThorsAnvil::Nisse::MCP;

TEST(StartLocalWeatherServer, Create)
{
    ClientArgs      args{.appPath = "Weather.prog"};
    Client          client{args};
}

TEST(StartLocalWeatherServer, SendDiscover)
{
    ClientArgs      args{.appPath = "Weather.prog"};
    Client          client{args};

    client.send<JsonRequestDiscovery>({}, [](JsonResponseDiscovery){});
}
