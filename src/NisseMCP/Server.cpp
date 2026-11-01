#include "Server.h"
#include "JsonRPC.h"
#include "ThorSerialize/JsonThor.h"
#include "ThorSerialize/PrinterConfig.h"

using namespace ThorsAnvil::Nisse::MCP;

ThorsAnvil::Serialize::PrinterConfig        Transport::outputConfig{ThorsAnvil::Serialize::OutputType::Stream};
int                                         Transport::count = 0;

Server::Server(Transport& transport)
    : transport{transport}
{}

void Server::run()
{
    Generic                     request;
    JsonRPCRequest<Generic>     jsonRPCrequest{request};
    while (transport.getRequestOrNotification(jsonRPCrequest))
    {
        auto find = actionMap.find(jsonRPCrequest.method);
        if (find == actionMap.end()) {
            // Unknown Action.
            continue;
        }
        find->second(jsonRPCrequest.id, request.getView());
    }
}

bool Transport::getRequestOrNotification(JsonRPCRequest<Generic>& jsonRPCrequest)
{
    return static_cast<bool>(input >> ThorsAnvil::Serialize::jsonImporter(jsonRPCrequest));
}
