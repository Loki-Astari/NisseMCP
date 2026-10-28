#ifndef THORSANVIL_NISSE_MCP_JSON_RPC_H
#define THORSANVIL_NISSE_MCP_JSON_RPC_H

#include "NisseMCPConfig.h"
#include "ThorSerialize/Traits.h"
#include <string>

namespace ThorsAnvil::Nisse::MCP
{

template<typename Param>
struct JsonRPCRequest
{
    std::string         jsonrpc;
    std::string         id;
    std::string         method;
    Param               params;
};

template<typename Param>
struct JsonRPCResponse
{
    std::string         jsonrpc;
    std::string         id;
    std::reference_wrapper<Param>        result;
};

using Generic = ThorsAnvil::Serialize::AnyBlock;

}

ThorsAnvil_Template_MakeTrait(1, ThorsAnvil::Nisse::MCP::JsonRPCRequest, jsonrpc, id, method, params);
ThorsAnvil_Template_MakeTrait(1, ThorsAnvil::Nisse::MCP::JsonRPCResponse, jsonrpc, id, result);

#endif
