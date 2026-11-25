#ifndef THORSANVIL_NISSE_MCP_ACTION_DISCOVERY_H
#define THORSANVIL_NISSE_MCP_ACTION_DISCOVERY_H

#include "NisseMCPConfig.h"
#include "DataDiscovery.h"

#include <string>

namespace ThorsAnvil::Nisse::MCP::Action
{

// https://modelcontextprotocol.io/specification/2026-07-28/schema#server%2Fdiscover
struct DiscoverRequest
{
    static std::string const method;
    using Request           = Data::RequestParams;
    using Response          = Data::DiscoverResult;
    using ClientResponse    = Data::DiscoverResultDecode;
};

}

#endif
