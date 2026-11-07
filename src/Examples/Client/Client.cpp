#include "NisseMCP/NisseMCP.h"
#include <string>
#include <iostream>

using ThorsAnvil::Nisse::MCP::Client;
using ThorsAnvil::Nisse::MCP::ClientArgs;
using ThorsAnvil::Nisse::MCP::Type;

int main(int argc, char* argv[])
{
    // 1 Argument: Name of MCP server that we will start locally.
    // 3 Arguments: Hostname/Port/Token of MCP server to establish connection to.

    ClientArgs      args;
    if (argc == 2) { // 1 argument
        args.appPath    = argv[1];
        args.type       = Type::Local;
    }
    else if (argc >= 3) {
        args.host       = argv[1];
        args.port       = std::stoi(argv[2]);
        args.token      = argc > 3 ? argv[3] : "";
        args.type       = Type::Server;
    }
    if (args.type == Type::Invalid) {
        std::cerr << "Invalid Arguments\n";
        return 1;
    }
    Client      client{args};
    ((void)client);
}
