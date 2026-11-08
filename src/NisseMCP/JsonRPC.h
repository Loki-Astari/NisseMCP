#ifndef THORSANVIL_NISSE_MCP_JSON_RPC_H
#define THORSANVIL_NISSE_MCP_JSON_RPC_H

#include "NisseMCPConfig.h"
#include "Common.h"
#include "SerializableId.h"
#include "ThorSerialize/Traits.h"
#include <string>
#include <string_view>

namespace ThorsAnvil::Nisse::MCP
{

using Generic       = ThorsAnvil::Serialize::AnyBlock;
using JsonId        = long;
using OptJsonId     = std::optional<JsonId>;

// Used for outgoing requests.
template<typename Param>
struct JsonRPCRequest
{
    std::string_view                    jsonrpc;
    OptJsonId                           id;         // id can be number / null
                                                    // Note: A notification can be sent either way and does not have an id.
                                                    //       As a result there is no response for a notification.
    std::reference_wrapper<std::string const> method;
    std::reference_wrapper<Param const>       params;

    public:
        JsonRPCRequest(JsonId id, std::string const& method, Param const& params)
            : jsonrpc{"2.0"}
            , id{std::move(id)}
            , method{method}
            , params{params}
        {}
        JsonRPCRequest(std::string const& method, Param const& params)
            : jsonrpc{"2.0"}
            , id{}
            , method{method}
            , params{params}
        {}
};

// Used for outgoing response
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

// Used for incoming messages.
// These may be request/notifications/response
struct JsonRPCInput
{
    std::string                         jsonrpc;
    OptSerializableId                   id;         // id can be number / string / null  (not support incoming Id's with String).
                                                    // Note: A notification can be sent either way and does not have an id.
                                                    //       As a result there is no response for a notification.
    OptString                           method;
    std::optional<Generic>              params;
    std::optional<Generic>              result;
    std::optional<Generic>              error;
};

struct NoData {};
template<typename ErrorData = std::optional<NoData>>
struct Error
{
    int                                 code;
    // TODO: Make this a string_view for outgoing. string for incoming.
    std::string                         message;
    // TODO: Make this a reference for outgoing and an object for incoming.
    ErrorData                           data;
    public:
        Error(int code, std::string_view message, ErrorData const& data)
            : code{code}
            , message{message}
            , data{data}
        {}
        Error()
        {}
};
template<typename ErrorData = std::optional<NoData>>
struct JsonRPCError
{
    std::string                         jsonrpc;
    OptSerializableId                   id;
    Error<ErrorData>                    error;
    public:
        JsonRPCError(OptSerializableId const& id, int code, std::string_view message, ErrorData const& data)
            : jsonrpc("2.0")
            , id{id}
            , error(code, message, data)
        {}
};


}

ThorsAnvil_Template_MakeTrait(1, ThorsAnvil::Nisse::MCP::JsonRPCRequest,    jsonrpc, id, method, params);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::JsonRPCInput,                  jsonrpc, id, method, params, result, error);
ThorsAnvil_Template_MakeTrait(1, ThorsAnvil::Nisse::MCP::JsonRPCResponse,   jsonrpc, id, result);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::NoData);
ThorsAnvil_Template_MakeTrait(1, ThorsAnvil::Nisse::MCP::Error,             code, message, data);
ThorsAnvil_Template_MakeTrait(1, ThorsAnvil::Nisse::MCP::JsonRPCError,      jsonrpc, id, error);

#endif
