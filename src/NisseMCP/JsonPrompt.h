#ifndef THORSANVIL_NISSE_MCP_JSON_PROMPT_H
#define THORSANVIL_NISSE_MCP_JSON_PROMPT_H

#include "NisseMCPConfig.h"
#include "Common.h"
#include "ThorSerialize/Traits.h"

#include <string>
#include <type_traits>

namespace ThorsAnvil::Nisse::MCP::Json
{
enum class Content {text, audio, resource_link, resource};

struct ContentText
{
    Content         type;   // => Always Content::text
    std::string     text;
    ContentText(std::string_view text)
        : type{Content::text}
        , text{text}
    {}
};
struct ContentAudio
{
    Content         type;   // => Always Content::audio
    std::string     data;
    std::string     mimeType;
    ContentAudio(std::string_view data, std::string_view mimeType)
        : type{Content::audio}
        , data{data}
        , mimeType{mimeType}
    {}
};
struct ContentResourceLink
{
    Content         type;
    std::string     uri;
    std::string     name;
    std::string     description;
    std::string     mimeType;
    ContentResourceLink(std::string_view uri, std::string_view name, std::string_view description, std::string_view mimeType)
        : type{Content::resource_link}
        , uri{uri}
        , name{name}
        , description{description}
        , mimeType{mimeType}
    {}
};
struct Resource
{
    std::string     uri;
    std::string     mimeType;
    std::string     text;
    Resource(std::string_view uri, std::string_view mimeType, std::string_view text)
        : uri{uri}
        , mimeType{mimeType}
        , text{text}
    {}
};
struct ContentResource
{
    Content         type;
    Resource        resource;
    ContentResource(std::string_view uri, std::string_view mimeType, std::string_view text)
        : type{Content::resource}
        , resource{uri, mimeType, text}
    {}
};
using ContentType = std::variant<ContentText, ContentAudio, ContentResourceLink, ContentResource>;

enum class Role {user, content};

struct PromptMessage
{
    Role            role;
    ContentType     content;
};
using PromptMessages  = std::vector<PromptMessage>;

struct Icon
{
    std::string     src;
    std::string     mimeType;
    Strings         sizes;
};
using OptIcon       = std::optional<Icon>;
using Icons         = std::vector<Icon>;
using OptIcons      = std::optional<Icons>;

struct Argument
{
    std::string     name;
    std::string     description;
    bool            required;
};
using Arguments     = std::vector<Argument>;
using OptArguments  = std::optional<Arguments>;


struct Prompt
{
    std::string     name;
    OptString       title;
    OptString       description;
    OptIcons        icons;
    OptArguments    arguments;
};
using Prompts = std::vector<Prompt>;


struct ResponsePromptList
{
    std::string     resultType;
    Prompts         prompts;
    std::string     nextCursor;
    long            ttlMs;
    std::string     cacheScope;
};
struct RequestPromptList
{
    static std::string const method;
    using Response = ResponsePromptList;
    OptString       cursor;
};
using ArgumentValue = std::map<std::string, std::string>;

struct ResponsePrompt
{
    std::string     resultType;
    std::string     description;
    PromptMessages  messages;
};
struct RequestPrompt
{
    static std::string const method;
    using Response = ResponsePrompt;
    std::string     name;
    ArgumentValue   arguments;
};
struct NotificationListChanged
{
    static std::string const method;
};


}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ContentText, type, text);
ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::ContentAudio, type, data, mimeType);
ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::ContentResourceLink, type, uri, name, description, mimeType);
ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::Resource, uri, mimeType, text);
ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::ContentResource, type, resource);

ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::PromptMessage, role, content);

ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::Icon, src, mimeType, sizes);
ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::Argument, name, description, required);

ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Json::Prompt, name, title, description, icons, arguments);

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ResponsePromptList, resultType, prompts, nextCursor, ttlMs, cacheScope);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::RequestPromptList, cursor);

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ResponsePrompt, resultType, description, messages);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::RequestPrompt, name, arguments);

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::NotificationListChanged);

#endif
