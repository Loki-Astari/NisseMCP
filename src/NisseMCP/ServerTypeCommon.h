#ifndef THORSANVIL_NISSE_MCP_SERVER_TYPE_COMMON_H
#define THORSANVIL_NISSE_MCP_SERVER_TYPE_COMMON_H

#include "NisseMCPConfig.h"
#include "ActionNotification.h"
#include "Reactor.h"

namespace ThorsAnvil::Nisse::MCP::ServerType
{
template<typename A>
class ServerTransport
{
    protected:
        ActionTransport<A>&                     transport;
        Data::OptProgressToken&                 progressToken;
    public:
        ServerTransport(Data::OptProgressToken& progressToken, ActionTransport<A>& transport)
            : transport{transport}
            , progressToken{progressToken}
        {}
        void sendProgress(double current, double max = 1.0)
        {
            if (progressToken.has_value()) {
                using Request = typename Action::ProgressNotification::Request;
                transport.template sendNotification<Action::ProgressNotification>(Request{.progressToken = progressToken.value(), .progress = current, .total = max});
            }
        }
};

}

#endif
