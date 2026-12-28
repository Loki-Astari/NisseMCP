#ifndef THORSANVIL_NISSE_MCP_DATA_INPUT_H
#define THORSANVIL_NISSE_MCP_DATA_INPUT_H

#include "NisseMCPConfig.h"
#include "DataCommon.h"
#include "DataContent.h"
#include "DataTool.h"

#include "ThorSerialize/Traits.h"

#include <string>
#include <vector>
#include <optional>
#include <utility>

namespace ThorsAnvil::Nisse::MCP::Data
{
enum ElicitMode {Form, Url};
using OptElicitMode = std::optional<ElicitMode>;

// ---------------------------------------------------------------------------------------------------------
// =========================================================================================================
// ---------------------------------------------------------------------------------------------------------
// https://modelcontextprotocol.io/specification/2026-07-28/schema#elicitrequestparams
struct ElicitRequestParams
{
    // For a Form   => mode is optional if it exists the value is "Form"
    //              => requestedSchema is required.
    // For a URL:   => mode is required and is Url
    //              => url is required.
    ElicitRequestParams(bool addMode, std::string message, RequestSchema schema)
        : mode{addMode ? ElicitMode::Form : OptElicitMode{}}
        , message{std:: move(message)}
        , requestedSchema{std::move(schema)}
        , url{}
    {}
    ElicitRequestParams(std::string message, RequestSchema schema)
        : ElicitRequestParams(false, std::move(message), std::move(schema))
    {}
    ElicitRequestParams(std::string message, std::string url)
        : mode{ElicitMode::Url}
        , message{std::move(message)}
        , requestedSchema{}
        , url{std::move(url)}
    {}
    OptElicitMode               mode;
    std::string                 message;
    OptRequestSchema            requestedSchema;
    OptString                   url;
};

// ---------------------------------------------------------------------------------------------------------
// =========================================================================================================
// ---------------------------------------------------------------------------------------------------------
// https://modelcontextprotocol.io/specification/2026-07-28/schema#createmessagerequestparams
struct CreateMessageRequestParams
{};

// ---------------------------------------------------------------------------------------------------------
// =========================================================================================================
// ---------------------------------------------------------------------------------------------------------
// https://modelcontextprotocol.io/specification/2026-07-28/schema#listrootsrequest
struct ListRootsRequestParams
{};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#inputrequests
template<typename Param>
struct InputRequest
{
    std::string                 method;
    Param                       params;
};

template<typename Param>
using InputRequests     = std::vector<std::pair<std::string, InputRequest<Param>>>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#inputrequiredresult
template<typename Param>
struct InputRequiredResult
{
    OptResultMetaObject         _meta;
    ResultType                  resultType;         // always: input_required
    InputRequests<Param>        inputRequests;
    OptString                   requestState;
    // [key: string]: unknown;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#inputresponses
// See DataCommon.h
}

ThorsAnvil_Template_MakeTrait(1, ThorsAnvil::Nisse::MCP::Data::InputRequiredResult,             _meta, resultType, inputRequests, requestState);
ThorsAnvil_Template_MakeTrait(1, ThorsAnvil::Nisse::MCP::Data::InputRequest,                    method, params);
// ==============
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ElicitRequestParams,             mode, message, requestedSchema, url);
// ==============
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::CreateMessageRequestParams);

// ==============
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ListRootsRequestParams);
// ==============


#endif
