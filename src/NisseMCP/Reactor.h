#ifndef THORSANVIL_NISSE_MCP_REACTOR_H
#define THORSANVIL_NISSE_MCP_REACTOR_H

#include "NisseMCPConfig.h"
#include "Common.h"
#include "Transport.h"

#include <string>
#include <string_view>
#include <functional>
#include <utility>

namespace ThorsAnvil::Nisse::MCP
{

class Transport;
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


class Reactor
{
    ActionMap       actionMap;
    Transport&      transport;
    public:
        Reactor(Transport& transport);
        void run();

        template<typename Request, typename Response>
        void addAction(std::string const& method, std::function<Response(Request&&, ActionTransport const&)>&& func)
        {
            actionMap[method] = [&, func = std::move(func)](OptSerializableId const& id, std::string_view param)
            {
                Request    request;
                if (!(param >> ThorsAnvil::Serialize::jsonImporter(request))) {
                    ThorsLogError("ThorsAnvil::Nisse::MCP::Reactor", "addAction", "Failed to decode a request: >", param, "<");
                    return;
                }

                ThorsLogInfo("ThorsAnvil::Nisse::MCP::Reactor", "addAction", "Handling request");
                Response response = func(std::move(request), ActionTransport{transport});
                ThorsLogInfo("ThorsAnvil::Nisse::MCP::Reactor", "addAction", "Handling request DONE");

                if (id.has_value()) {
                    ThorsLogInfo("ThorsAnvil::Nisse::MCP::Reactor", "addAction", "Sending response");
                    transport.sendResponse(id.value(), response);
                }
            };
        }
};

}

#endif
