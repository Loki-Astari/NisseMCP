#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_WEATHER_SERVER_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_WEATHER_SERVER_H

#include "NisseMCP/Server.h"

class WeatherServer: public ThorsAnvil::Nisse::MCP::Server
{
    public:
        WeatherServer(ThorsAnvil::Nisse::MCP::ServerArgs const& args);
};

#endif
