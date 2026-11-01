#ifndef THORSANVIL_NISSE_MCP_SERVER_H
#define THORSANVIL_NISSE_MCP_SERVER_H

#include "NisseMCPConfig.h"
#include "Common.h"
#include "JsonRPC.h"
#include "ThorSerialize/JsonThor.h"
#include "ThorSerialize/PrinterConfig.h"

#include <atomic>
#include <functional>
#include <map>

namespace ThorsAnvil::Nisse::MCP
{

template<typename Response>
using ResponseCB    = std::function<void(Response const&)>;
using ResponseFunc  = std::function<void(std::string_view)>;
using ResponseMap   = std::map<long, ResponseFunc>;

using ActionFunc    = std::function<void(OptSerializableId const&, std::string_view)>;
using ActionMap     = std::map<std::string, ActionFunc>;

class Transport
{
    static ThorsAnvil::Serialize::PrinterConfig     outputConfig;
    static std::atomic<long>                        count;

    ResponseMap         responseMap;
    std::istream&       input;
    std::ostream&       output;

    // Each call returns a unique id, even when called from several threads at once.
    // Relaxed ordering is enough: we only need uniqueness, not ordering with other memory.
    static long getNextId()
    {
        return count.fetch_add(1, std::memory_order_relaxed) + 1;
    }

    public:
        Transport(std::istream& in, std::ostream& out)
            : input{in}
            , output{out}
        {}
        virtual ~Transport()    {}

        template<typename Request, typename Response>
        void sendRequest(std::string method, Request const& request, ResponseCB<Response>&& action)
        {
            long id = getNextId();
            responseMap[id] = [action = std::move(action)](std::string_view result)
            {
                Response        response;
                result >> ThorsAnvil::Serialize::jsonImporter(response);
                action(response);
            };
            output << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{id, std::move(method), request}, outputConfig);
        }
        template<typename Request>
        void sendNotification(std::string method, Request const& request)
        {
            output << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{std::move(method), request}, outputConfig);
        }
        template<typename Response>
        void sendResponse(SerializableId id, Response const& response)
        {
            output << ThorsAnvil::Serialize::jsonExporter(JsonRPCResponse<Response const>{std::move(id), response}, outputConfig);
        }

        bool getRequestOrNotification(JsonRPCInput& request);
};

class ActionTransport
{
    Transport&      transport;
    public:
        ActionTransport(Transport& transport)
            : transport{transport}
        {}

        template<typename Request, typename Response>
        void sendRequest(std::string method, Request const& request, ResponseCB<Response>&& action) const
        {
            transport.sendRequest(std::forward<std::string>(method), request, std::move(action));
        }
        template<typename Request>
        void sendNotification(std::string method, Request const& request)    const
        {
            transport.sendNotification(std::forward<std::string>(method), request);
        }
};


class Server
{
    ActionMap       actionMap;
    Transport&      transport;
    public:
        Server(Transport& transport);
        void run();

        template<typename Request, typename Response>
        void addAction(std::string const& method, std::function<Response(Request&&, ActionTransport const&)>&& func)
        {
            actionMap[method] = [&, func = std::move(func)](OptSerializableId const& id, std::string_view param)
            {
                Request    request;
                if (!(param >> ThorsAnvil::Serialize::jsonImporter(request))) {
                    ThorsLogError("ThorsAnvil::Nisse::MCP::Server", "addAction", "Failed to decode a request: >", param, "<");
                    return;
                }

                ThorsLogInfo("ThorsAnvil::Nisse::MCP::Server", "addAction", "Handling request");
                Response response = func(std::move(request), ActionTransport{transport});
                ThorsLogInfo("ThorsAnvil::Nisse::MCP::Server", "addAction", "Handling request DONE");

                if (id.has_value()) {
                    ThorsLogInfo("ThorsAnvil::Nisse::MCP::Server", "addAction", "Sending response");
                    transport.sendResponse(id.value(), response);
                }
            };
        }
};
}

#endif
