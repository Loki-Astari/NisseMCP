#include "Server.h"
#include "JsonRPC.h"
#include "ThorSerialize/JsonThor.h"
#include "ThorSerialize/PrinterConfig.h"

using namespace ThorsAnvil::Nisse::MCP;

ThorsAnvil::Serialize::PrinterConfig     Server::outputConfig{ThorsAnvil::Serialize::OutputType::Stream};

Server::Server(ServerArgs const& /*args*/)
{}

void Server::run()
{
    JsonRPCRequest<Generic>     request;
    while (std::cin >> ThorsAnvil::Serialize::jsonImporter(request))
    {
        auto find = actionMap.find(request.method);
        if (find == actionMap.end()) {
            // Unknown Action.
            continue;
        }
        find->second(request.id, request.params.getView());
    }
}
