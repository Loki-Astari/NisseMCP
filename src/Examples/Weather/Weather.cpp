#include "WeatherServer.h"
#include "ThorsLogging/ThorsLogging.h"

int main()
{
    ThorsLogLevelSet(9);
    try
    {
        // 0 Argument:      Server communicates over std::cin/std::cout
        // 1 Argument:      Set up a socket (argument 1 is the port)
        // TODO convert command line arguments to args.
        ThorsAnvil::Nisse::MCP::ServerArgs      args;
        WeatherServer                           server{args};

        server.run();
    }
    catch (std::exception const& e)
    {
        std::cerr << "Server Fail: " << e.what() << "\n";
    }
    catch (...)
    {
        std::cerr << "Server Fail: unknown\n";
    }
}
