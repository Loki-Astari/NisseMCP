#ifndef THORSANVIL_NISSE_MCP_JSON_DISCOVERY_H
#define THORSANVIL_NISSE_MCP_JSON_DISCOVERY_H

#include "NisseMCPConfig.h"
#include "DataCommon.h"

#include "ThorSerialize/SerUtil.h"
#include "ThorSerialize/Traits.h"

#include <string>

namespace ThorsAnvil::Nisse::MCP::Data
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
    ResultType                  resultType          = ResultType::complete;
    CRefVersions                supportedVersions;
    ServerCapabilities          capabilities;
    OptResultMetaObject         _meta;
    OptStringView               instructions;
    long                        ttlMs               = 60'000;
    CacheScope                  cacheScope;
    //  TODO [key: string]: unknown;
};
struct DiscoverResultDecode
{
    // Variant used on the client end to decode the result.
    ResultType                  resultType          = ResultType::complete;
    Versions                    supportedVersions;
    ServerCapabilities          capabilities;
    OptResultMetaObject         _meta;
    OptString                   instructions;
    long                        ttlMs               = 60'000;
    CacheScope                  cacheScope          = CacheScope::Public;
    //  TODO [key: string]: unknown;
};
// https://modelcontextprotocol.io/specification/2026-07-28/schema#requestparams
struct RequestParams
{
    RequestMetaObject           _meta;
};

}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::Capability,          listChanged);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::CapabilityResource,  subscribe, listChanged);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ServerCapabilities,  prompts, tools, resources);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::RequestParams,       _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::DiscoverResult,      resultType, supportedVersions, capabilities, _meta, instructions, ttlMs, cacheScope);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::DiscoverResultDecode,resultType, supportedVersions, capabilities, _meta, instructions, ttlMs, cacheScope);

#endif
