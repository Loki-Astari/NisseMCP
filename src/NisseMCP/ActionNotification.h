#ifndef THORSANVIL_NISSE_MCP_ACTION_NOTIFICATION_H
#define THORSANVIL_NISSE_MCP_ACTION_NOTIFICATION_H

#include "NisseMCPConfig.h"
#include "Action.h"
#include "DataNotification.h"

namespace ThorsAnvil::Nisse::MCP::Action
{

// https://modelcontextprotocol.io/specification/2026-07-28/schema#notifications/progress
struct ProgressNotification
{
    ACTION_METHOD(notifications/progress)
    static bool constexpr    inputRequestValid{false};
    using Request           = Data::ProgressNotificationParams;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#loggingmessagenotification
template<typename T>
struct LoggingMessageNotification
{
    ACTION_METHOD(notifications/message)
    static bool constexpr    inputRequestValid{false};
    using Request           = Data::LoggingMessageNotificationParams<T>;
};

}

#endif
