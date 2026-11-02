#ifndef THORSANVIL_NISSE_MCP_JSON_DISCOVERY_H
#define THORSANVIL_NISSE_MCP_JSON_DISCOVERY_H

#include "NisseMCPConfig.h"
#include "JsonCommon.h"
#include "SerializableId.h"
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
struct ResponseDiscovery
{
    std::string                 resultType;         // "complete"
    CRefVersions                supportedVersions;
    ServerCapabilities          capabilities;
    OptResponseMeta             _meta;
    OptStringView               instructions;
    long                        ttlMs;
    std::string                 cacheScope;         // "public" / "private"
};
// https://modelcontextprotocol.io/specification/2026-07-28/schema#requestparams
struct RequestDiscovery
{
    static std::string const method;
    using Response = ResponseDiscovery;
    RequestMeta                 _meta;
};


}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::Capability, listChanged);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::CapabilityResource, subscribe, listChanged);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ServerCapabilities, prompts, tools, resources);

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::RequestDiscovery, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ResponseDiscovery, resultType, supportedVersions, capabilities, _meta, instructions, ttlMs, cacheScope);

#endif
