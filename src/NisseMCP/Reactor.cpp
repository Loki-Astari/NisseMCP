#include "Reactor.h"

using namespace ThorsAnvil::Nisse::MCP;

Reactor::Reactor(Transport& transport)
    : transport{transport}
{}

void Reactor::run()
{
    Generic                     request;
    JsonRPCInput                jsonRPCrequest{request};
    while (transport.getRequestOrNotification(jsonRPCrequest))
    {
        auto find = actionMap.find(jsonRPCrequest.method);
        if (find == actionMap.end()) {
            ThorsLogError("ThorsAnvil::Nisse::MCP::Reactor", "run", "Uknown method called: >", jsonRPCrequest.method, "<");
            continue;
        }
        ThorsLogInfo("ThorsAnvil::Nisse::MCP::Reactor", "run", "Handling Request: ", jsonRPCrequest.method);
        find->second(jsonRPCrequest.id, request.getView());
    }
}
