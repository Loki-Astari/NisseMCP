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

// https://modelcontextprotocol.io/specification/2026-07-28/schema#implementation
struct Implementation
{
    OptIcons                    icons;
    std::string                 name;
    OptString                   title;
    std::string                 version;
    OptString                   description;
    OptString                   websiteUrl;
};
using OptImplementation = std::optional<Implementation>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#clientcapabilities
struct ClientCapabilities
{
    // experimental?    { [key: string]: JSONObject };
    // roots?           {};
    // sampling?        { context?: JSONObject; tools?: JSONObject };
    // elicitation?     { form?: JSONObject; url?: JSONObject };
    // extensions?      { [key: string]: JSONObject };
};
struct Capability
{
    std::optional<bool>        listChanged;
};
struct CapabilityResource
{
    std::optional<bool>         subscribe;
    std::optional<bool>         listChanged;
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

// https://modelcontextprotocol.io/specification/2026-07-28/schema#resultmetaobject
struct DiscoveryResponseMeta
{
    Implementation              serverInfo;
};
using OptDiscoveryResponseMeta = std::optional<DiscoveryResponseMeta>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#requestmetaobject
struct DiscoveryRequestMeta
{
    OptSerializableId           progressToken;      // Note: https://modelcontextprotocol.io/specification/2026-07-28/schema#progresstoken
    Version                     protocolVersion;
    OptImplementation           clientInfo;
    ClientCapabilities          clientCapabilities;
    OptLoggingLevel             logLevel;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#discoverresult
struct ResponseDiscovery
{
    std::string                 resultType;         // "complete"
    CRefVersions                supportedVersions;
    ServerCapabilities          capabilities;
    OptDiscoveryResponseMeta    _meta;
    OptStringView               instructions;
    long                        ttlMs;
    std::string                 cacheScope;         // "public" / "private"
};
// https://modelcontextprotocol.io/specification/2026-07-28/schema#requestparams
struct RequestDiscovery
{
    static std::string const method;
    using Response = ResponseDiscovery;
    DiscoveryRequestMeta        _meta;
};


}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::Implementation, icons, name, title, version, description, websiteUrl);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ClientCapabilities);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::Capability, listChanged);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::CapabilityResource, subscribe, listChanged);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ServerCapabilities, prompts, tools, resources);

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::DiscoveryRequestMeta, progressToken, protocolVersion, clientInfo, clientCapabilities, logLevel);
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Json::DiscoveryRequestMeta, {"protocolVersion", "io.modelcontextprotocol/protocolVersion"}, {"clientInfo", "io.modelcontextprotocol/clientInfo"}, {"clientCapabilities", "io.modelcontextprotocol/clientCapabilities"}, {"logLevel", "io.modelcontextprotocol/logLevel"});

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::DiscoveryResponseMeta, serverInfo);
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Json::DiscoveryResponseMeta, {"serverInfo", "io.modelcontextprotocol/serverInfo"});

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::RequestDiscovery, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ResponseDiscovery, resultType, supportedVersions, capabilities, _meta, instructions, ttlMs, cacheScope);

#endif
