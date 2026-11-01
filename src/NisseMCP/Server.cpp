#include "Server.h"
#include "JsonRPC.h"
#include "ThorSerialize/JsonThor.h"
#include "ThorSerialize/PrinterConfig.h"

#include <variant>
#include <string>

using namespace ThorsAnvil::Nisse::MCP;

ThorsAnvil::Serialize::PrinterConfig        Transport::outputConfig{ThorsAnvil::Serialize::OutputType::Stream};
std::atomic<long>                           Transport::count{0};

Server::Server(Transport& transport)
    : transport{transport}
{}

void Server::run()
{
    Generic                     request;
    JsonRPCInput                jsonRPCrequest{request};
    while (transport.getRequestOrNotification(jsonRPCrequest))
    {
        auto find = actionMap.find(jsonRPCrequest.method);
        if (find == actionMap.end()) {
            ThorsLogError("ThorsAnvil::Nisse::MCP::Server", "run", "Uknown method called: >", jsonRPCrequest.method, "<");
            continue;
        }
        ThorsLogInfo("ThorsAnvil::Nisse::MCP::Server", "run", "Handling Request: ", jsonRPCrequest.method);
        find->second(jsonRPCrequest.id, request.getView());
    }
}

bool Transport::getRequestOrNotification(JsonRPCInput& jsonRPCrequest)
{
    std::string    line;
    jsonRPCrequest.id.reset();
    jsonRPCrequest.method.clear();
    jsonRPCrequest.params.get().reset();
    while (std::getline(input, line))
    {
        if (!(line >> ThorsAnvil::Serialize::jsonImporter(jsonRPCrequest))) {
            ThorsLogError("ThorsAnvil::Nisse::MCP::Transport", "getRequestOrNotification", "Input line is not valid JsonRPC: >", line, "<");
            continue;
        }
        // Does not contain a result then we have a request or a notification.
        // Return to caller.
        if (!jsonRPCrequest.result.has_value()) {
            return true;
        }

        // We have a result on the input stream.
        // We handle these in the transport layer.
        if (!jsonRPCrequest.id.has_value()) {
            ThorsLogError("ThorsAnvil::Nisse::MCP::Transport", "getRequestOrNotification", "This is a response but does not have an ID field");
            continue;
        }
        if (!std::holds_alternative<long>(jsonRPCrequest.id.value())) {
            ThorsLogError("ThorsAnvil::Nisse::MCP::Transport", "getRequestOrNotification", "Nisse::MCP use long for the JsonRPC ID field but a string was used");
            continue;
        }
        long id = std::get<long>(jsonRPCrequest.id.value());
        auto find = responseMap.find(id);
        if (find == responseMap.end()) {
            ThorsLogError("ThorsAnvil::Nisse::MCP::Transport", "getRequestOrNotification", "No Callback function was found for the response object");
            continue;
        }
        // Found the action we have to execute for this response.
        ThorsLogInfo("ThorsAnvil::Nisse::MCP::Transport", "getRequestOrNotification", "Response: Id:", id, " >", line, "<");
        find->second(jsonRPCrequest.result.value().getView());
        // No need to keep track of this request anymore.
        responseMap.erase(find);
        jsonRPCrequest.result.reset();
    }
    return false;
}
