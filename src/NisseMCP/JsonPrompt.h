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
enum class Role {user, content};
using OptRole = std::optional<Role>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#annotations
struct Annotation
{
    OptRole         audience;
    OptLong         priority;
    OptString       lastModified;
};
using OptAnnotation = std::optional<Annotation>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#textcontent
struct ContentText
{
    //Content         type;   // => Always text
    std::string     text;
    OptAnnotation   annotations;
    // _meta
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Json::ContentText, text);
    ThorsAnvil_TypeFieldName(type);
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#imagecontent
struct ContentImage
{
    //Content         type;   // => Always image
    std::string     data;
    std::string     mimeType;
    OptAnnotation   annotations;
    // _meta
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Json::ContentText, image);
    ThorsAnvil_TypeFieldName(type);
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#audiocontent
struct ContentAudio
{
    // Content         type;   // => Always audio
    std::string     data;
    std::string     mimeType;
    OptAnnotation   annotations;
    // _meta
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Json::ContentAudio, audio);
    ThorsAnvil_TypeFieldName(type);
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#resourcelink
struct ContentResourceLink
{
    // Content         type;    // => Always resource_link
    OptIcons        icons;
    std::string     name;
    OptString       title;
    std::string     uri;
    OptString       description;
    OptString       mimeType;
    OptAnnotation   annotations;
    OptLong         size;
    // _meta
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Json::ContentResourceLink, resource_link);
    ThorsAnvil_TypeFieldName(type);
};

// Resource is an amalgamation of these two types.
// https://modelcontextprotocol.io/specification/2026-07-28/schema#blobresourcecontents
// https://modelcontextprotocol.io/specification/2026-07-28/schema#textresourcecontents
struct Resource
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
struct ContentEmbededResource
{
    //Content         type; // => Always resource
    Resource        resource;
    OptAnnotation   annotations;
    // _meta
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Json::ContentEmbededResource, resource);
    ThorsAnvil_TypeFieldName(type);
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#contentblock
using ContentBlock = std::variant<ContentText, ContentImage, ContentAudio, ContentResourceLink, ContentEmbededResource>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#promptmessage
struct PromptMessage
{
    Role                role;
    ContentBlock        content;
};
using PromptMessages  = std::vector<PromptMessage>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#promptargument
struct Argument
{
    std::string         name;
    OptString           title;
    OptString           description;
    OptBool             required;
};
using Arguments     = std::vector<Argument>;
using OptArguments  = std::optional<Arguments>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#prompt
struct Prompt
{
    std::string         name;
    OptString           title;
    OptString           description;
    OptIcons            icons;
    OptArguments        arguments;
};
using Prompts = std::vector<Prompt>;
using RefPrompts = std::vector<std::reference_wrapper<Prompt>>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#listpromptsresult
struct ResponsePromptList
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
struct RequestPromptList
{
    static std::string const method;
    using Response = ResponsePromptList;
    RequestMeta         _meta;
    OptString           cursor;
};
using ArgumentValues = std::map<std::string, std::string>;
using OptArgumentValues = std::optional<ArgumentValues>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#inputresponses
struct InputResponse
{
};
using OptInputResponse = std::optional<InputResponse>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#getpromptresult
// See Also https://modelcontextprotocol.io/specification/2026-07-28/schema#getpromptresultresponse as "InputRequiredResult" can also be returned.
struct ResponsePrompt
{
    OptResponseMeta     _meta;
    ResultType          resultType;
    OptString           description;
    PromptMessages      messages;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#getpromptrequestparams
struct RequestPrompt
{
    static std::string const method;
    using Response = ResponsePrompt;
    RequestMeta         _meta;
    OptInputResponse    inputResponses;
    OptString           requestState;
    std::string         name;
    OptArgumentValues   arguments;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#notificationmetaobject
struct NotificationMeta
{
    OptSerializableId       subscriptionId;        // “io.modelcontextprotocol/subscriptionId”?: RequestId;
    // [key: string]: unknown;
};
using OptNotificationMeta = std::optional<NotificationMeta>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#notificationparams
struct NotificationListChanged
{
    static std::string const method;
    OptNotificationMeta     _meta;
};


}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::Annotation, audience, priority, lastModified);

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ContentText, text, annotations);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ContentImage, data, mimeType, annotations);
ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::ContentAudio, data, mimeType, annotations);
ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::ContentResourceLink, icons, name, title, uri, description, mimeType, annotations, size);
ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::Resource, uri, mimeType, text, blob);
ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::ContentEmbededResource, resource, annotations);

ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::PromptMessage, role, content);

ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::Argument, name, title, description, required);

ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::Prompt, name, title, description, icons, arguments);

ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::InputResponse);

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ResponsePromptList, _meta, resultType, prompts, nextCursor, ttlMs, cacheScope);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::RequestPromptList, _meta, cursor);

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ResponsePrompt, _meta, resultType, description, messages);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::RequestPrompt, _meta, inputResponses, requestState, name, arguments);

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::NotificationMeta, subscriptionId);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::NotificationListChanged, _meta);

#endif
