#ifndef THORSANVIL_NISSE_MCP_JSON_COMMON_H
#define THORSANVIL_NISSE_MCP_JSON_COMMON_H

#include "Common.h"
#include "SerializableId.h"
#include "ThorSerialize/Traits.h"

namespace ThorsAnvil::Nisse::MCP::Json
{

enum class ResultType {complete};
enum class CacheScope {Public, Private};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#icon
struct Icon
{
    std::string                 src;
    OptString                   mimeType;
    OptStrings                  sizes;
    Theme                       theme;
};
using Icons = std::vector<Icon>;
using OptIcons = std::optional<Icons>;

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

// https://modelcontextprotocol.io/specification/2026-07-28/schema#resultmetaobject
struct ResponseMeta
{
    Implementation              serverInfo;
};
using OptResponseMeta = std::optional<ResponseMeta>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#clientcapabilities
struct ClientCapabilities
{
    // experimental?    { [key: string]: JSONObject };
    // roots?           {};
    // sampling?        { context?: JSONObject; tools?: JSONObject };
    // elicitation?     { form?: JSONObject; url?: JSONObject };
    // extensions?      { [key: string]: JSONObject };
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#requestmetaobject
struct RequestMeta
{
    OptSerializableId           progressToken;      // Note: https://modelcontextprotocol.io/specification/2026-07-28/schema#progresstoken
    Version                     protocolVersion;
    OptImplementation           clientInfo;
    ClientCapabilities          clientCapabilities;
    OptLoggingLevel             logLevel;
};

}

ThorsAnvil_MakeEnumAlt(ThorsAnvil::Nisse::MCP::Json::CacheScope, "public", "private");

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::Icon, src, mimeType, sizes, theme);

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::Implementation, icons, name, title, version, description, websiteUrl);

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ClientCapabilities);

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::RequestMeta, progressToken, protocolVersion, clientInfo, clientCapabilities, logLevel);
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Json::RequestMeta, {"protocolVersion", "io.modelcontextprotocol/protocolVersion"}, {"clientInfo", "io.modelcontextprotocol/clientInfo"}, {"clientCapabilities", "io.modelcontextprotocol/clientCapabilities"}, {"logLevel", "io.modelcontextprotocol/logLevel"});

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ResponseMeta, serverInfo);
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Json::ResponseMeta, {"serverInfo", "io.modelcontextprotocol/serverInfo"});


#endif
