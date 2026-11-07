#ifndef THORSANVIL_NISSE_MCP_JSON_DISCOVERY_H
#define THORSANVIL_NISSE_MCP_JSON_DISCOVERY_H

#include "NisseMCPConfig.h"
#include "JsonCommon.h"
#include "ThorSerialize/SerUtil.h"
#include "ThorSerialize/Traits.h"
#include <string>

namespace ThorsAnvil::Nisse::MCP::Json
{

struct Capability
{
    OptBool                     listChanged;
};
struct CapabilityResource
{
    OptBool                     subscribe;
    OptBool                     listChanged;
};
using OptCapability = std::optional<Capability>;
using OptCapabilityResource = std::optional<CapabilityResource>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#servercapabilities
struct ServerCapabilities
{
    // experimental?        { [key: string]: JSONObject };
    // logging?             JSONObject;
    // completions?         JSONObject;
    OptCapability               prompts;
    OptCapability               tools;
    OptCapabilityResource       resources;
    // extensions?          { [key: string]: JSONObject };
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#discoverresult
struct DiscoverResult
{
    ResultType                  resultType;
    CRefVersions                supportedVersions;
    ServerCapabilities          capabilities;
    OptResultMetaObject         _meta;
    OptStringView               instructions;
    long                        ttlMs;
    CacheScope                  cacheScope;
    //  TODO [key: string]: unknown;
};
struct DiscoverResultDecode
{
    // Variant used on the client end to decode the result.
    ResultType                  resultType;
    Versions                    supportedVersions;
    ServerCapabilities          capabilities;
    OptResultMetaObject         _meta;
    OptString                   instructions;
    long                        ttlMs;
    CacheScope                  cacheScope;
    //  TODO [key: string]: unknown;
};
// https://modelcontextprotocol.io/specification/2026-07-28/schema#requestparams
struct RequestParams
{
    RequestMetaObject           _meta;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#server%2Fdiscover
struct DiscoverRequest
{
    static std::string const method;
    using Request           = RequestParams;
    using Response          = DiscoverResult;
    using ClientResponse    = DiscoverResultDecode;
};


}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::Capability,          listChanged);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::CapabilityResource,  subscribe, listChanged);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ServerCapabilities,  prompts, tools, resources);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::RequestParams,       _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::DiscoverResult,      resultType, supportedVersions, capabilities, _meta, instructions, ttlMs, cacheScope);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::DiscoverResultDecode,resultType, supportedVersions, capabilities, _meta, instructions, ttlMs, cacheScope);

#endif
