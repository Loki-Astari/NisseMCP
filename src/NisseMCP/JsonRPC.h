#ifndef THORSANVIL_NISSE_MCP_JSON_RPC_H
#define THORSANVIL_NISSE_MCP_JSON_RPC_H

#include "NisseMCPConfig.h"
#include "SerializableId.h"
#include "ThorSerialize/Traits.h"
#include <string>

namespace ThorsAnvil::Nisse::MCP
{

using Generic = ThorsAnvil::Serialize::AnyBlock;

template<typename Param>
struct JsonRPCRequest
{
    std::string                         jsonrpc;
    OptSerializableId                   id;         // id can be number / string / null
                                                    // Note: A notification can be sent either way and does not have an id.
                                                    //       As a result there is no response for a notification.
    std::string                         method;
    std::reference_wrapper<Param>       params;

    public:
        JsonRPCRequest(SerializableId id, std::string method, Param& params)
            : jsonrpc{"2.0"}
            , id{std::move(id)}
            , method{std::move(method)}
            , params{params}
        {}
        JsonRPCRequest(std::string method, Param& params)
            : jsonrpc{"2.0"}
            , id{}
            , method{std::move(method)}
            , params{params}
        {}
        // Used when reading a request.
        // Initialize empty get ready to read data.
        JsonRPCRequest(Param& params)
            : jsonrpc{""}
            , id{}
            , method{}
            , params{params}
        {}
};

struct JsonRPCInput: public JsonRPCRequest<Generic>
{
    std::optional<Generic>              result;
    using JsonRPCRequest<Generic>::JsonRPCRequest;
};

template<typename Param>
struct JsonRPCResponse
{
    std::string                         jsonrpc;
    SerializableId                      id;         // id can be number / string (response must have an id no null value allowed).
    std::reference_wrapper<Param>       result;
    public:
        JsonRPCResponse(SerializableId id, Param& result)
            : jsonrpc{"2.0"}
            , id{std::move(id)}
            , result{result}
        {}
};

}

ThorsAnvil_Template_MakeTrait(1, ThorsAnvil::Nisse::MCP::JsonRPCRequest, jsonrpc, id, method, params);
ThorsAnvil_ExpandTrait(ThorsAnvil::Nisse::MCP::JsonRPCRequest<ThorsAnvil::Nisse::MCP::Generic>          , ThorsAnvil::Nisse::MCP::JsonRPCInput, result);
ThorsAnvil_Template_MakeTrait(1, ThorsAnvil::Nisse::MCP::JsonRPCResponse, jsonrpc, id, result);

#endif
