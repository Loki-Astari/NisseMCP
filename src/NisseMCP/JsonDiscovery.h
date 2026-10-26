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
    std::string         name;
    std::string         version;
};
struct ClientCapabilities
{
};
struct Capability
{
};
struct ServerCapabilities
{
    Capability          tools;
    Capability          resources;
};
struct Meta
{
    std::string         protocolVersion;
    ClientInfo          clientInfo;
    ClientCapabilities  clientCapabilities;
};

struct JsonResponseDiscovery
{
    std::string                 resultType;
    std::vector<std::string>    supportedVersions;
    ServerCapabilities          capabilities;
    Meta                        _meta;
    std::string                 instructions;
    long                        ttlMs;
    std::string                 cacheScope;
};
struct JsonRequestDiscovery
{
    using Response = JsonResponseDiscovery;
    Meta                _meta;
};


}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::ClientInfo, name, version);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::ClientCapabilities);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Capability);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::ServerCapabilities, tools, resources);

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Meta, protocolVersion, clientInfo, clientCapabilities);
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Meta, {"protocolVersion", "io.modelcontextprotocol/protocolVersion"}, {"clientCapabilities", "io.modelcontextprotocol/clientInfo"});

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::JsonRequestDiscovery, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::JsonResponseDiscovery, resultType, supportedVersions, capabilities, _meta, instructions, ttlMs, cacheScope);

#endif
