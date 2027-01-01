#ifndef THORSANVIL_NISSE_MCP_SERVER_TYPE_COMMON_H
#define THORSANVIL_NISSE_MCP_SERVER_TYPE_COMMON_H

#include "NisseMCPConfig.h"
#include "ActionNotification.h"
#include "DataCommon.h"
#include "Reactor.h"

namespace ThorsAnvil::Nisse::MCP::ServerType
{
template<typename A>
class ServerTransport
{
    protected:
        ActionTransport<A>&                     transport;
        Data::RequestMetaObject&                meta;
    public:
        ServerTransport(Data::RequestMetaObject& meta, ActionTransport<A>& transport)
            : transport{transport}
            , meta{meta}
        {}
        void sendProgress(double current, double max = 1.0)
        {
            if (meta.progressToken.has_value()) {
                using Request = Action::ProgressNotification::Request;
                transport.template sendNotification<Action::ProgressNotification>(Request{.progressToken = meta.progressToken.value(), .progress = current, .total = max});
            }
        }
        template<typename T>
        void sendLog(Data::LoggingLevel loglevel, OptString const& logger, T const& data)
        {
            if (loglevel >= meta.logLevel.value_or(Data::LoggingLevel::Emergency)) {
                using Request = Action::LoggingMessageNotification<T>::Request;
                transport.template sendNotification<Action::LoggingMessageNotification<T>>(Request{.level = loglevel, .logger = logger, .data = data});
            }
        }
};

}

#endif
