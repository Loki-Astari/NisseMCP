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
// https://modelcontextprotocol.io/specification/2026-07-28/schema#textcontent
struct TextContent
{
    //Content         type;   // => Always text
    std::string         text;
    OptAnnotations      annotations;
    OptMetaObject /*veraoff*/       _meta;
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Json::TextContent, text);
    ThorsAnvil_TypeFieldName(type);
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#imagecontent
struct ImageContent
{
    //Content         type;   // => Always image
    std::string         data;
    std::string         mimeType;
    OptAnnotations      annotations;
    OptMetaObject /*veraoff*/       _meta;
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Json::ImageContent, image);
    ThorsAnvil_TypeFieldName(type);
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#audiocontent
struct AudioContent
{
    // Content         type;   // => Always audio
    std::string         data;
    std::string         mimeType;
    OptAnnotations      annotations;
    OptMetaObject /*veraoff*/       _meta;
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
    OptAnnotations      annotations;
    OptLong             size;
    OptMetaObject /*veraoff*/       _meta;
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Json::ResourceLink, resource_link);
    ThorsAnvil_TypeFieldName(type);
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#embeddedresource
struct EmbeddedResource
{
    //Content         type; // => Always resource
    TextBlobResourceContent    resource;
    OptAnnotations      annotations;
    OptMetaObject /*veraoff*/       _meta;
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
    OptMetaObject       _meta;
};
using Prompts = std::vector<Prompt>;
using RefPrompts = std::vector<std::reference_wrapper<Prompt>>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#listpromptsresult
struct ListPromptsResult
{
    RefPrompts          prompts;
    ResultType          resultType;
    OptString           nextCursor;
    CacheScope          cacheScope;
    long                ttlMs;
    OptResultMetaObject _meta;
    // TODO [key: string]: unknown;
};
struct ListPromptsResultDecode
{
    Prompts             prompts;
    ResultType          resultType;
    OptString           nextCursor;
    CacheScope          cacheScope;
    long                ttlMs;
    OptResultMetaObject _meta;
    // TODO [key: string]: unknown;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#getpromptresult
struct GetPromptResult
{
    OptResultMetaObject _meta;
    ResultType          resultType;
    OptString           description;
    PromptMessages      messages;
    // TODO [key: string]: unknown;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#getpromptrequestparams
struct GetPromptRequestParams
{
    RequestMetaObject   _meta;
    OptInputResponses   inputResponses;
    OptString           requestState;
    std::string         name;
    OptArgumentValues   arguments;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#prompts%2Flist
struct PromptList
{
    static std::string const method;
    using Request           = PaginatedRequestParams;
    using Response          = ListPromptsResult;
    using ClientResponse    = ListPromptsResultDecode;
    using List     = Prompt;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#prompts%2Fget
struct PromptGet
{
    static std::string const method;
    using Request  = GetPromptRequestParams;
    using Response = GetPromptResult;   // or InputRequiredResult
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#notifications%2Fprompts%2Flist_changed
struct PromptListChangedNotification
{
    static std::string const method;
    using Request  = NotificationParams;
    // Notification no response
};

}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::TextContent,                 text, annotations, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ImageContent,                data, mimeType, annotations, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::AudioContent,                data, mimeType, annotations, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ResourceLink,                icons, name, title, uri, description, mimeType, annotations, size, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::EmbeddedResource,            resource, annotations, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::PromptMessage,               role, content);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::PromptArgument,              name, title, description, required);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::Prompt,                      name, title, description, icons, arguments, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ListPromptsResult,           _meta, resultType, prompts, nextCursor, ttlMs, cacheScope);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ListPromptsResultDecode,     _meta, resultType, prompts, nextCursor, ttlMs, cacheScope);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::PaginatedRequestParams,      _meta, cursor);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::GetPromptResult,             _meta, resultType, description, messages);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::GetPromptRequestParams,      _meta, inputResponses, requestState, name, arguments);

#endif
