#include "NisseMCP/NisseMCP.h"
#include <string>
#include <string_view>

using ThorsAnvil::Nisse::MCP::Client;
using ThorsAnvil::Nisse::MCP::ClientConfig;
using ThorsAnvil::Nisse::MCP::ClientConfigBuilder;

ClientConfig buildConfig(std::vector<std::string_view> const& args)
{
    if (args.size() == 1) {
        return ClientConfigBuilder{args[0], {}}.build();
    }
    else {
        return ClientConfigBuilder{args[0], std::atoi(args[1].data()), args.size() > 2 ? args[2] : ""}.build();
    }
}
int main(int argc, char* argv[])
{
    // 1 Argument: Name of MCP server that we will start locally.
    // 3 Arguments: Hostname/Port/Token of MCP server to establish connection to.

    Client      client{buildConfig({argv + 1, argv + argc})};
    ((void)client);
}
