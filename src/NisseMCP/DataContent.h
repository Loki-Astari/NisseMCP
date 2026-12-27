#ifndef THORSANVIL_NISSE_MCP_DATA_CONTENT_H
#define THORSANVIL_NISSE_MCP_DATA_CONTENT_H

#include "NisseMCPConfig.h"
#include "DataCommon.h"

#include "ThorSerialize/Traits.h"

#include <string>
#include <variant>
#include <vector>

namespace ThorsAnvil::Nisse::MCP::Data
{
// https://modelcontextprotocol.io/specification/2026-07-28/schema#textcontent
struct TextContent
{
    //Content         type;   // => Always text
    std::string         text;
    OptAnnotations      annotations;
    OptMetaObject /*veraoff*/       _meta;
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Data::TextContent, text);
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
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Data::ImageContent, image);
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
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Data::AudioContent, audio);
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
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Data::ResourceLink, resource_link);
    ThorsAnvil_TypeFieldName(type);
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#embeddedresource
struct EmbeddedResource
{
    //Content         type; // => Always resource
    TextBlobResourceContent    resource;
    OptAnnotations      annotations;
    OptMetaObject /*veraoff*/       _meta;
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Data::EmbeddedResource, resource);
    ThorsAnvil_TypeFieldName(type);
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#contentblock
using ContentBlock = std::variant<TextContent, ImageContent, AudioContent, ResourceLink, EmbeddedResource>;
using ContentBlocks = std::vector<ContentBlock>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#inputresponses
enum Action {Accept, Decline, Cancel};
struct InputResponseRequest
{
    Action              action;
    OptMapPODValue      content;
};
using InputResponses = std::map<std::string, InputResponseRequest>;
using OptInputResponses = std::optional<InputResponses>;
}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::TextContent,                 text, annotations, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ImageContent,                data, mimeType, annotations, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::AudioContent,                data, mimeType, annotations, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ResourceLink,                icons, name, title, uri, description, mimeType, annotations, size, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::EmbeddedResource,            resource, annotations, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::InputResponseRequest,        action, content);

ThorsAnvil_MakeEnumAlt(ThorsAnvil::Nisse::MCP::Data::Action,                    "accept", "decline", "cancel");

#endif
