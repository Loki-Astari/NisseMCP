#ifndef THORSANVIL_NISSE_MCP_JSON_COMMON_H
#define THORSANVIL_NISSE_MCP_JSON_COMMON_H

#include "Common.h"
#include "SerializableId.h"
#include "ThorSerialize/Traits.h"

namespace ThorsAnvil::Nisse::MCP::Json
{

enum class ResultType {complete};
enum class CacheScope {Public, Private};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#role
enum class Role {user, assistant};
using OptRole = std::optional<Role>;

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
struct ResultMetaObject
{
    Implementation              serverInfo;
};
using OptResultMetaObject = std::optional<ResultMetaObject>;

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
struct RequestMetaObject
{
    OptSerializableId           progressToken;      // Note: https://modelcontextprotocol.io/specification/2026-07-28/schema#progresstoken
    Version                     protocolVersion;
    OptImplementation           clientInfo;
    ClientCapabilities          clientCapabilities;
    OptLoggingLevel             logLevel;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#paginatedrequestparams
struct PaginatedRequestParams
{
    RequestMetaObject   _meta;
    OptString           cursor;
};
using ArgumentValues = std::map<std::string, std::string>;
using OptArgumentValues = std::optional<ArgumentValues>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#annotations
struct Annotations
{
    OptRole             audience;
    OptLong             priority;
    OptString           lastModified;
};
using OptAnnotations = std::optional<Annotations>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#inputresponses
struct InputResponses
{
};
using OptInputResponses = std::optional<InputResponses>;


// TextBlobResourceContent is an amalgamation of these two types.
// https://modelcontextprotocol.io/specification/2026-07-28/schema#blobresourcecontents
// https://modelcontextprotocol.io/specification/2026-07-28/schema#textresourcecontents
struct TextBlobResourceContent
{
    std::string         uri;
    OptString           mimeType;
    // _meta
    //
    // A resource should have one of these two.
    // No automated way of enforcing this currently.
    // Need to explicitly code this (assuming we want to check)
    OptString           text;
    OptString           blob;
};
using TextBlobResourceContents = std::vector<TextBlobResourceContent>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#notificationmetaobject
struct NotificationMetaObject
{
    OptSerializableId   subscriptionId;        // “io.modelcontextprotocol/subscriptionId”?: RequestId;
    // [key: string]: unknown;
};
using OptNotificationMetaObject = std::optional<NotificationMetaObject>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#notificationparams
struct NotificationParams
{
    OptNotificationMetaObject     _meta;
};

}

ThorsAnvil_MakeEnumAlt(ThorsAnvil::Nisse::MCP::Json::CacheScope,                "public", "private");

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::Icon,                        src, mimeType, sizes, theme);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::Implementation,              icons, name, title, version, description, websiteUrl);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ClientCapabilities);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::RequestMetaObject,           progressToken, protocolVersion, clientInfo, clientCapabilities, logLevel);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ResultMetaObject,            serverInfo);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::Annotations,                 audience, priority, lastModified);
ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::InputResponses);
ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::TextBlobResourceContent,    uri, mimeType, text, blob);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::NotificationMetaObject,      subscriptionId);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::NotificationParams,          _meta);

ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Json::RequestMetaObject,        {"protocolVersion", "io.modelcontextprotocol/protocolVersion"}, {"clientInfo", "io.modelcontextprotocol/clientInfo"}, {"clientCapabilities", "io.modelcontextprotocol/clientCapabilities"}, {"logLevel", "io.modelcontextprotocol/logLevel"});
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Json::ResultMetaObject,         {"serverInfo", "io.modelcontextprotocol/serverInfo"});

#endif
