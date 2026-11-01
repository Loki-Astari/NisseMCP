#ifndef THORSANVIL_NISSE_MCP_JSON_DISCOVERY_H
#define THORSANVIL_NISSE_MCP_JSON_DISCOVERY_H

#include "NisseMCPConfig.h"
#include "Common.h"
#include "ThorSerialize/SerUtil.h"
#include "ThorSerialize/Traits.h"
#include <string>

namespace ThorsAnvil::Nisse::MCP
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

struct JsonResponseDiscovery
{
    std::string                 resultType;
    std::reference_wrapper<std::vector<Version> const>        supportedVersions;
    ServerCapabilities          capabilities;
    DiscoveryResponseMeta       _meta;
    std::string_view            instructions;
    long                        ttlMs;
    std::string                 cacheScope;
};
struct JsonRequestDiscovery
{
    using Response = JsonResponseDiscovery;
    DiscoveryRequestMeta        _meta;
};


}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::ClientInfo, name, version);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::ClientCapabilities);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Capability, listChanged);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::ServerCapabilities, prompts, tools, resources);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::ServerInfo, name, version);

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::DiscoveryRequestMeta, protocolVersion, clientInfo, clientCapabilities);
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::DiscoveryRequestMeta, {"protocolVersion", "io.modelcontextprotocol/protocolVersion"}, {"clientInfo", "io.modelcontextprotocol/clientInfo"}, {"clientCapabilities", "io.modelcontextprotocol/clientCapabilities"});

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::DiscoveryResponseMeta, serverInfo);
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::DiscoveryResponseMeta, {"serverInfo", "io.modelcontextprotocol/serverInfo"});

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::JsonRequestDiscovery, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::JsonResponseDiscovery, resultType, supportedVersions, capabilities, _meta, instructions, ttlMs, cacheScope);

#endif
