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

        template<typename Request>
        void sendRequest(Request const& request, ResponseCB<typename Request::Response>&& action) const
        {
            transport.sendRequest(request, std::move(action));
        }
        template<typename Request>
        void sendNotification(Request const& request)    const
        {
            transport.sendNotification(request);
        }
};


class Reactor
{
    ActionMap       actionMap;
    Transport&      transport;
    bool            running;

    public:
        Reactor(Transport& transport);
        void run();

        bool isRunning() const {return running;}

        template<typename Request>
        void addAction(std::function<typename Request::Response(Request&&, ActionTransport const&)>&& func)
        {
            actionMap[Request::method] = [&, func = std::move(func)](OptSerializableId const& id, std::string_view param)
            {
                using Response = typename Request::Response;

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
