#ifndef THORSANVIL_NISSE_MCP_DATA_NOTIFICATION_H
#define THORSANVIL_NISSE_MCP_DATA_NOTIFICATION_H

#include "NisseMCPConfig.h"
#include "DataCommon.h"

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


}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ProgressNotificationParams,      _meta, progressToken, progress, total, message);

#endif
