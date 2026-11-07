#include "Reactor.h"

using namespace ThorsAnvil::Nisse::MCP;

Reactor::Reactor(Transport& transport)
    : transport{transport}
    , running{false}
{}

class Active
{
    bool&   marker;
    public:
        Active(bool& value)
            : marker{value}
        {
            marker = true;
        }
        ~Active()
        {
            marker = false;
        }
};

void Reactor::run()
{
    Active                      active{running};

    JsonRPCInput                jsonRPCrequest;
    while (transport.getRequestOrNotification(jsonRPCrequest))
    {
        auto find = actionMap.find(jsonRPCrequest.method.value());
        if (find == actionMap.end()) {
            ThorsLogError("ThorsAnvil::Nisse::MCP::Reactor", "run", "Uknown method called: >", jsonRPCrequest.method.value(), "<");
            continue;
        }
        ThorsLogInfo("ThorsAnvil::Nisse::MCP::Reactor", "run", "Handling Request: ", jsonRPCrequest.method.value());
        find->second(jsonRPCrequest.id, jsonRPCrequest.params.value().getView());
    }
}
