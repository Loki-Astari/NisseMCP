#ifndef THORSANVIL_NISSE_MCP_JSON_PROMPT_H
#define THORSANVIL_NISSE_MCP_JSON_PROMPT_H

#include "NisseMCPConfig.h"
#include "JsonCommon.h"
#include "ThorSerialize/Traits.h"

#include <functional>
#include <string>
#include <type_traits>

namespace ThorsAnvil::Nisse::MCP::Json
{
enum class Content {text, audio, resource_link, resource};

struct ContentText
{
    //Content         type;   // => Always Content::text
    std::string     text;
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Json::ContentText, text);
    ThorsAnvil_TypeFieldName(type);
};
struct ContentAudio
{
    // Content         type;   // => Always Content::audio
    std::string     data;
    std::string     mimeType;
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Json::ContentAudio, audio);
    ThorsAnvil_TypeFieldName(type);
};
struct ContentResourceLink
{
    // Content         type;    // => Always Content::resource_link
    std::string     uri;
    std::string     name;
    std::string     description;
    std::string     mimeType;
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Json::ContentResourceLink, resource_link);
    ThorsAnvil_TypeFieldName(type);
};
struct Resource
{
    std::string     uri;
    std::string     mimeType;
    std::string     text;
};
struct ContentResource
{
    //Content         type; // => Always Content::resource
    Resource        resource;
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Json::ContentResource, resource);
    ThorsAnvil_TypeFieldName(type);
};
using ContentType = std::variant<ContentText, ContentAudio, ContentResourceLink, ContentResource>;

enum class Role {user, content};

struct PromptMessage
{
    Role            role;
    ContentType     content;
};
using PromptMessages  = std::vector<PromptMessage>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#promptargument
struct Argument
{
    std::string     name;
    OptString       title;
    OptString       description;
    OptBool         required;
};
using Arguments     = std::vector<Argument>;
using OptArguments  = std::optional<Arguments>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#prompt
struct Prompt
{
    std::string     name;
    OptString       title;
    OptString       description;
    OptIcons        icons;
    OptArguments    arguments;
};
using Prompts = std::vector<Prompt>;
using RefPrompts = std::vector<std::reference_wrapper<Prompt>>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#listpromptsresult
struct ResponsePromptList
{
    OptResponseMeta _meta;
    std::string     resultType;
    RefPrompts      prompts;
    OptString       nextCursor;
    long            ttlMs;
    std::string     cacheScope;
    //  [key: string]: unknown;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#paginatedrequestparams
struct RequestPromptList
{
    static std::string const method;
    using Response = ResponsePromptList;
    RequestMeta     _meta;
    OptString       cursor;
};
using ArgumentValues = std::map<std::string, std::string>;

struct ResponsePrompt
{
    std::string     resultType;
    OptString       description;
    PromptMessages  messages;
};
struct RequestPrompt
{
    static std::string const method;
    using Response = ResponsePrompt;
    std::string     name;
    ArgumentValues  arguments;
};
struct NotificationListChanged
{
    static std::string const method;
};


}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ContentText, text);
ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::ContentAudio, data, mimeType);
ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::ContentResourceLink, uri, name, description, mimeType);
ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::Resource, uri, mimeType, text);
ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::ContentResource, resource);

ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::PromptMessage, role, content);

ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::Argument, name, title, description, required);

ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::Prompt, name, title, description, icons, arguments);

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ResponsePromptList, _meta, resultType, prompts, nextCursor, ttlMs, cacheScope);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::RequestPromptList, _meta, cursor);

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ResponsePrompt, resultType, description, messages);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::RequestPrompt, name, arguments);

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::NotificationListChanged);

#endif
