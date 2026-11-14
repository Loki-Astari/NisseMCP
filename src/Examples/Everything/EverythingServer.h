#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_SERVER_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_SERVER_H

#include "NisseMCP/Server.h"

// Copy of the Everything server:
//    https://github.com/modelcontextprotocol/servers/tree/main/src/everything

class EverythingServer: public ThorsAnvil::Nisse::MCP::Server
{
    public:
        EverythingServer(ThorsAnvil::Nisse::MCP::Transport& transport);
};

#endif
