#ifndef THORSANVIL_NISSE_MCP_ACTION_COMPLETION_H
#define THORSANVIL_NISSE_MCP_ACTION_COMPLETION_H

#include "NisseMCPConfig.h"
#include "DataCompletion.h"


namespace ThorsAnvil::Nisse::MCP::Action
{

// https://modelcontextprotocol.io/specification/2026-07-28/schema#completion/complete
struct CompletionComplete
{
    static std::string const method;
    using Request           = Data::CompleteRequestParams;
    using Response          = Data::CompleteResult;
    using ClientResponse    = Data::CompleteResultDecode;
};

}

#endif
