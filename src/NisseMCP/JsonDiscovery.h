#ifndef THORSANVIL_NISSE_MCP_JSON_DISCOVERY_H
#define THORSANVIL_NISSE_MCP_JSON_DISCOVERY_H

#include "NisseMCPConfig.h"
#include "Common.h"
#include "ThorSerialize/SerUtil.h"
#include "ThorSerialize/Traits.h"
#include <string>

namespace ThorsAnvil::Nisse::MCP::Json
{

struct ClientInfo
{
    std::string                 name;
    std::string                 version;
};
struct ClientCapabilities
{
};
struct Capability
{
    std::optional<bool>        listChanged;
};
struct ServerCapabilities
{
    std::optional<Capability>  prompts;
    std::optional<Capability>  tools;
    std::optional<Capability>  resources;
};
struct ServerInfo
{
    std::string_view            name;
    std::string_view            version;
};
struct DiscoveryResponseMeta
{
    ServerInfo                  serverInfo;
};
struct DiscoveryRequestMeta
{
    std::string                 protocolVersion;
    ClientInfo                  clientInfo;
    ClientCapabilities          clientCapabilities;
};

struct ResponseDiscovery
{
    std::string                 resultType;
    std::reference_wrapper<std::vector<Version> const>        supportedVersions;
    ServerCapabilities          capabilities;
    DiscoveryResponseMeta       _meta;
    std::string_view            instructions;
    long                        ttlMs;
    std::string                 cacheScope;
};
struct RequestDiscovery
{
    static std::string const method;
    using Response = ResponseDiscovery;
    DiscoveryRequestMeta        _meta;
};


}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ClientInfo, name, version);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ClientCapabilities);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::Capability, listChanged);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ServerCapabilities, prompts, tools, resources);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ServerInfo, name, version);

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::DiscoveryRequestMeta, protocolVersion, clientInfo, clientCapabilities);
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Json::DiscoveryRequestMeta, {"protocolVersion", "io.modelcontextprotocol/protocolVersion"}, {"clientInfo", "io.modelcontextprotocol/clientInfo"}, {"clientCapabilities", "io.modelcontextprotocol/clientCapabilities"});

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::DiscoveryResponseMeta, serverInfo);
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Json::DiscoveryResponseMeta, {"serverInfo", "io.modelcontextprotocol/serverInfo"});

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::RequestDiscovery, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ResponseDiscovery, resultType, supportedVersions, capabilities, _meta, instructions, ttlMs, cacheScope);

#endif
