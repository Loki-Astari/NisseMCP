#ifndef THORSANVIL_NISSE_MCP_DATA_INPUT_H
#define THORSANVIL_NISSE_MCP_DATA_INPUT_H

#include "NisseMCPConfig.h"
#include "DataCommon.h"

#include "ThorSerialize/Traits.h"

#include <string>
#include <map>
#include <optional>

namespace ThorsAnvil::Nisse::MCP::Data
{

// https://modelcontextprotocol.io/specification/2026-07-28/schema#inputrequests
using InputRequests     = std::map<std::string, std::string>;
using OptInputRequests  = std::optional<InputRequests>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#inputrequiredresult
struct InputRequiredResult
{
    OptResultMetaObject         _meta;
    std::string                 resultType;
    OptInputRequests            inputRequests;
    OptString                   requestState;
    // [key: string]: unknown;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#inputresponses
// See DataCommon.h
}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::InputRequiredResult,             _meta, resultType, inputRequests, requestState);

#endif
