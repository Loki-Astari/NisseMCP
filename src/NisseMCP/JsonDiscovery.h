#ifndef THORSANVIL_NISSE_MCP_JSON_DISCOVERY_H
#define THORSANVIL_NISSE_MCP_JSON_DISCOVERY_H

#include "NisseMCPConfig.h"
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
};
struct ServerCapabilities
{
    Capability                  tools;
    Capability                  resources;
};
struct ServerInfo
{
    std::string                 name;
    std::string                 version;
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
    std::vector<std::string>    supportedVersions;
    ServerCapabilities          capabilities;
    DiscoveryResponseMeta       _meta;
    std::string                 instructions;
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
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Capability);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::ServerCapabilities, tools, resources);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::ServerInfo, name, version);

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::DiscoveryRequestMeta, protocolVersion, clientInfo, clientCapabilities);
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::DiscoveryRequestMeta, {"protocolVersion", "io.modelcontextprotocol/protocolVersion"}, {"clientInfo", "io.modelcontextprotocol/clientInfo"}, {"clientCapabilities", "io.modelcontextprotocol/clientCapabilities"});

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::DiscoveryResponseMeta, serverInfo);
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::DiscoveryResponseMeta, {"serverInfo", "io.modelcontextprotocol/serverInfo"});

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::JsonRequestDiscovery, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::JsonResponseDiscovery, resultType, supportedVersions, capabilities, _meta, instructions, ttlMs, cacheScope);

#endif
