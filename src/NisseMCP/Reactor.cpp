#include "Reactor.h"

using namespace ThorsAnvil::Nisse::MCP;

NISSEMCP_HEADER_ONLY_INCLUDE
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

NISSEMCP_HEADER_ONLY_INCLUDE
void Reactor::run()
{
    Active                      active{running};

    JsonRPCInput                jsonRPCrequest;
    while (transport.getRequestOrNotification(jsonRPCrequest))
    {
        if (jsonRPCrequest.method.value_or("").starts_with("rpc.")) {
            std::stringstream   message;
            message << ThorsAnvil::Serialize::jsonExporter(jsonRPCrequest, Transport::outputConfig());
            ThorsLogError("ThorsAnvil::Nisse::MCP::Reactor", "run", "Handling Request: ", "invaid JSONRPC command: ", message.str());

            if (jsonRPCrequest.id.has_value()) {
                // Don't send an error for a bad notification.
                // Note: We can only reply to requests not notification.
                transport.sendError(jsonRPCrequest.id, MCPInvalidRequest{LogInfoInternal{"me", message.str()}}, "ThorsAnvil::Nisse::MCP::Reactor", "run", "Invalid method");
            }
            continue;
        }
        auto find = actionMap.find(jsonRPCrequest.method.value());
        if (find == actionMap.end()) {
            std::stringstream   message;
            message << ThorsAnvil::Serialize::jsonExporter(jsonRPCrequest, Transport::outputConfig());
            ThorsLogError("ThorsAnvil::Nisse::MCP::Reactor", "run", "Handling Request: ", "invaid JSONRPC command: ", message.str());

            if (jsonRPCrequest.id.has_value()) {
                // Don't send an error for a bad notification.
                // Note: We can only reply to requests not notification.
                transport.sendError(jsonRPCrequest.id, MCPMethodNotFound{LogInfoInternal{"me", message.str()}}, "ThorsAnvil::Nisse::MCP::Reactor", "run", "Invalid method");
            }
            continue;
        }
        ThorsLogInfo("ThorsAnvil::Nisse::MCP::Reactor", "run", "Handling Request: ", jsonRPCrequest.method.value());
        find->second(jsonRPCrequest.id, jsonRPCrequest.params.value().getView());
    }
}
