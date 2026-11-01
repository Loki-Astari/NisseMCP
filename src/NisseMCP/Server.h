#ifndef THORSANVIL_NISSE_MCP_SERVER_H
#define THORSANVIL_NISSE_MCP_SERVER_H

#include "NisseMCPConfig.h"
#include "Common.h"
#include "JsonRPC.h"
#include "ThorSerialize/JsonThor.h"
#include "ThorSerialize/PrinterConfig.h"
#include <functional>
#include <map>

namespace ThorsAnvil::Nisse::MCP
{

class Transport
{
    static ThorsAnvil::Serialize::PrinterConfig     outputConfig;
    static int                                      count;
    std::istream&       input;
    std::ostream&       output;

    public:
        Transport(std::istream& in, std::ostream& out)
            : input{in}
            , output{out}
        {}
        virtual ~Transport()    {}

        template<typename Request>
        void sendRequest(std::string method, Request const& request)
        {
            output << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{++count, std::move(method), request}, outputConfig);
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

        bool getRequestOrNotification(JsonRPCRequest<Generic>& request);
};

class ActionTransport
{
    Transport&      transport;
    public:
        ActionTransport(Transport& transport)
            : transport{transport}
        {}

        template<typename Request> void sendRequest(std::string method, Request const& request)         const {transport.sendRequest(std::forward<std::string>(method), request);}
        template<typename Request> void sendNotification(std::string method, Request const& request)    const {transport.sendNotification(std::forward<std::string>(method), request);}
};

using Action    = std::function<void(OptSerializableId const&, std::string_view)>;
using ActionMap = std::map<std::string, Action>;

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
                param >> ThorsAnvil::Serialize::jsonImporter(request);

                Response response = func(std::move(request), ActionTransport{transport});

                if (id.has_value()) {
                    transport.sendResponse(id.value(), response);
                }
            };
        }
};
}

#endif
