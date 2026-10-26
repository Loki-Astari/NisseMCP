#include <gtest/gtest.h>
#include "NisseMCP/Client.h"
#include "NisseMCP/NisseMCP.h"

using namespace ThorsAnvil::Nisse::MCP;

TEST(StartLocalWeatherServer, Create)
{
    ClientArgs      args{.appPath = "Weather.prog"};
    Client          client{args};
}
