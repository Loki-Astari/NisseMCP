#include "Reactor.h"
#include "ThorSerialize/JsonThor.h"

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
        if (!jsonRPCrequest.method.has_value() || jsonRPCrequest.method.value().starts_with("rpc.")) {
            std::stringstream   message;
            message << ThorsAnvil::Serialize::jsonExporter(jsonRPCrequest, Transport::outputConfig);
            LogInfoInternal     log{"me", message.str()};

            transport.sendError<LogInfo>(jsonRPCrequest.id, -32600, "Invalid Request", log, "ThorsAnvil::Nisse::MCP::Reactor", "run", "Invalid method");
            continue;
        }
        auto find = actionMap.find(jsonRPCrequest.method.value());
        if (find == actionMap.end()) {
            std::stringstream   message;
            message << ThorsAnvil::Serialize::jsonExporter(jsonRPCrequest, Transport::outputConfig);
            LogInfoInternal     log{"me", message.str()};

            transport.sendError<LogInfo>(jsonRPCrequest.id, -32601, "Method not found", log, "ThorsAnvil::Nisse::MCP::Reactor", "run", "Invalid method");
            continue;
        }
        ThorsLogInfo("ThorsAnvil::Nisse::MCP::Reactor", "run", "Handling Request: ", jsonRPCrequest.method.value());
        find->second(jsonRPCrequest.id, jsonRPCrequest.params.value().getView());
    }
}
