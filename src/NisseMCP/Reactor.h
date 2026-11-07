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

        template<typename Action>
        void sendRequest(typename Action::Request const& request, ResponseCB<typename Action::Response>&& action) const
        {
            transport.sendRequest<Action>(request, std::move(action));
        }
        template<typename Action>
        void sendNotification(typename Action::Request const& request)    const
        {
            transport.sendNotification<Action>(request);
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

        template<typename Action>
        void addAction(std::function<typename Action::Response(typename Action::Request&&, ActionTransport const&)>&& func)
        {
            actionMap[Action::method] = [&, func = std::move(func)](OptSerializableId const& id, std::string_view param)
            {
                using Request  = typename Action::Request;
                using Response = typename Action::Response;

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
                    transport.sendResponse<Action>(id.value(), response);
                }
            };
        }
};

}

#endif
