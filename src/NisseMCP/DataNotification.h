#ifndef THORSANVIL_NISSE_MCP_DATA_NOTIFICATION_H
#define THORSANVIL_NISSE_MCP_DATA_NOTIFICATION_H

#include "NisseMCPConfig.h"
#include "DataCommon.h"
#include <functional>

// https://modelcontextprotocol.io/specification/2026-07-28/schema#notifications/progress
namespace ThorsAnvil::Nisse::MCP::Data
{

// https://modelcontextprotocol.io/specification/2026-07-28/schema#progressnotificationparams
struct ProgressNotificationParams
{
    OptNotificationMetaObject   /**/_meta;
    ProgressToken                   progressToken;
    double                          progress;
    OptDouble                       total;
    OptString                       message;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#loggingmessagenotificationparams
template<typename T>
struct LoggingMessageNotificationParams
{
    OptNotificationMetaObject   /**/_meta;
    Data::LoggingLevel              level;
    OptString                       logger;
    std::reference_wrapper<T const> data;
};

}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ProgressNotificationParams,      _meta, progressToken, progress, total, message);
ThorsAnvil_Template_MakeTrait(1, ThorsAnvil::Nisse::MCP::Data::LoggingMessageNotificationParams,      _meta, level, logger, data);

#endif
