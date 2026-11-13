#include "NisseMCP/NisseMCP.h"
#include <string>
#include <iostream>

using ThorsAnvil::Nisse::MCP::Client;
using ThorsAnvil::Nisse::MCP::ClientArgsBuilder;
using ThorsAnvil::Nisse::MCP::Type;

int main(int argc, char* argv[])
{
    // 1 Argument: Name of MCP server that we will start locally.
    // 3 Arguments: Hostname/Port/Token of MCP server to establish connection to.

    ClientArgsBuilder   argsBuilder;
    if (argc == 2) { // 1 argument
        argsBuilder.setApp(argv[1], {});
    }
    else if (argc >= 3) {
        argsBuilder.setService(argv[1], std::stoi(argv[2]), argc > 3 ? argv[3] : "");
    }
    Client      client{argsBuilder.build()};
    ((void)client);
}
