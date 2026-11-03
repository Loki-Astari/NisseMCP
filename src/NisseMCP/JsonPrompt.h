#ifndef THORSANVIL_NISSE_MCP_JSON_PROMPT_H
#define THORSANVIL_NISSE_MCP_JSON_PROMPT_H

#include "JsonCommon.h"
#include "NisseMCPConfig.h"
#include "JsonCommon.h"
#include "ThorSerialize/Traits.h"

#include <functional>
#include <string>
#include <type_traits>

namespace ThorsAnvil::Nisse::MCP::Json
{
// https://modelcontextprotocol.io/specification/2026-07-28/schema#role
enum class Role {user, assistant};
using OptRole = std::optional<Role>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#annotations
struct Annotation
{
    OptRole             audience;
    OptLong             priority;
    OptString           lastModified;
};
using OptAnnotation = std::optional<Annotation>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#textcontent
struct TextContent
{
    //Content         type;   // => Always text
    std::string         text;
    OptAnnotation       annotations;
    // _meta
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Json::TextContent, text);
    ThorsAnvil_TypeFieldName(type);
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#imagecontent
struct ImageContent
{
    //Content         type;   // => Always image
    std::string         data;
    std::string         mimeType;
    OptAnnotation       annotations;
    // _meta
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Json::ImageContent, image);
    ThorsAnvil_TypeFieldName(type);
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#audiocontent
struct AudioContent
{
    // Content         type;   // => Always audio
    std::string         data;
    std::string         mimeType;
    OptAnnotation       annotations;
    // _meta
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Json::AudioContent, audio);
    ThorsAnvil_TypeFieldName(type);
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#resourcelink
struct ResourceLink
{
    // Content         type;    // => Always resource_link
    OptIcons            icons;
    std::string         name;
    OptString           title;
    std::string         uri;
    OptString           description;
    OptString           mimeType;
    OptAnnotation       annotations;
    OptLong             size;
    // _meta
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Json::ResourceLink, resource_link);
    ThorsAnvil_TypeFieldName(type);
};

// Resource is an amalgamation of these two types.
// https://modelcontextprotocol.io/specification/2026-07-28/schema#blobresourcecontents
// https://modelcontextprotocol.io/specification/2026-07-28/schema#textresourcecontents
struct TextBlobResourceContents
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

// https://modelcontextprotocol.io/specification/2026-07-28/schema#embeddedresource
struct EmbeddedResource
{
    //Content         type; // => Always resource
    TextBlobResourceContents    resource;
    OptAnnotation       annotations;
    // _meta
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Json::EmbeddedResource, resource);
    ThorsAnvil_TypeFieldName(type);
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#contentblock
using ContentBlock = std::variant<TextContent, ImageContent, AudioContent, ResourceLink, EmbeddedResource>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#promptmessage
struct PromptMessage
{
    Role                role;
    ContentBlock        content;
};
using PromptMessages  = std::vector<PromptMessage>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#promptargument
struct PromptArgument
{
    std::string         name;
    OptString           title;
    OptString           description;
    OptBool             required;
};
using PromptArguments     = std::vector<PromptArgument>;
using OptPromptArguments  = std::optional<PromptArguments>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#prompt
struct Prompt
{
    std::string         name;
    OptString           title;
    OptString           description;
    OptIcons            icons;
    OptPromptArguments  arguments;
};
using Prompts = std::vector<Prompt>;
using RefPrompts = std::vector<std::reference_wrapper<Prompt>>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#listpromptsresult
struct ListPromptsResult
{
    OptResponseMeta     _meta;
    ResultType          resultType;
    RefPrompts          prompts;
    OptString           nextCursor;
    long                ttlMs;
    CacheScope          cacheScope;
    //  [key: string]: unknown;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#paginatedrequestparams
struct PaginatedRequestParams
{
    RequestMeta         _meta;
    OptString           cursor;
};
using ArgumentValues = std::map<std::string, std::string>;
using OptArgumentValues = std::optional<ArgumentValues>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#inputresponses
struct InputResponses
{
};
using OptInputResponses = std::optional<InputResponses>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#getpromptresult
// See Also https://modelcontextprotocol.io/specification/2026-07-28/schema#getpromptresultresponse as "InputRequiredResult" can also be returned.
struct GetPromptResult
{
    OptResponseMeta     _meta;
    ResultType          resultType;
    OptString           description;
    PromptMessages      messages;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#getpromptrequestparams
struct GetPromptRequestParams
{
    RequestMeta         _meta;
    OptInputResponses   inputResponses;
    OptString           requestState;
    std::string         name;
    OptArgumentValues   arguments;
};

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

// https://modelcontextprotocol.io/specification/2026-07-28/schema#prompts%2Flist
struct PromptList
{
    static std::string const method;
    using Request  = PaginatedRequestParams;
    using Response = ListPromptsResult;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#prompts%2Fget
struct PromptGet
{
    static std::string const method;
    using Request  = GetPromptRequestParams;
    using Response = GetPromptResult;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#notifications%2Fprompts%2Flist_changed
struct PromptListChangedNotification
{
    static std::string const method;
    using Request  = NotificationParams;
    // Notification no response
};

}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::Annotation,                  audience, priority, lastModified);

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::TextContent,                 text, annotations);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ImageContent,                data, mimeType, annotations);
ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::AudioContent,               data, mimeType, annotations);
ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::ResourceLink,               icons, name, title, uri, description, mimeType, annotations, size);
ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::TextBlobResourceContents,   uri, mimeType, text, blob);
ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::EmbeddedResource,           resource, annotations);

ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::PromptMessage,              role, content);

ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::PromptArgument,             name, title, description, required);

ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::Prompt,                     name, title, description, icons, arguments);

ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::InputResponses);

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ListPromptsResult,           _meta, resultType, prompts, nextCursor, ttlMs, cacheScope);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::PaginatedRequestParams,      _meta, cursor);

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::GetPromptResult,             _meta, resultType, description, messages);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::GetPromptRequestParams,      _meta, inputResponses, requestState, name, arguments);

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::NotificationMetaObject,      subscriptionId);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::NotificationParams,          _meta);

#endif
