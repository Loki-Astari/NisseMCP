#ifndef THORSANVIL_NISSE_MCP_JSON_CONTENT_H
#define THORSANVIL_NISSE_MCP_JSON_CONTENT_H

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
using ContentBlocks = std::vector<ContentBlock>;

}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::TextContent,                 text, annotations, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ImageContent,                data, mimeType, annotations, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::AudioContent,                data, mimeType, annotations, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ResourceLink,                icons, name, title, uri, description, mimeType, annotations, size, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::EmbeddedResource,            resource, annotations, _meta);

#endif
