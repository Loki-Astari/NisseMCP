#ifndef THORSANVIL_NISSE_MCP_DATA_CONTENT_H
#define THORSANVIL_NISSE_MCP_DATA_CONTENT_H

#include "NisseMCPConfig.h"
#include "DataCommon.h"

#include "ThorSerialize/Traits.h"
#include "ThorSerialize/CustomSerializer.h"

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

// https://modelcontextprotocol.io/specification/2026-07-28/schema#elicitresult
enum ElicitResultAction {Accept, Decline, Cancel};
struct ElicitResult
{
    ElicitResultAction      action;
    OptMapPODValue          content;
};
// https://modelcontextprotocol.io/specification/2026-07-28/schema#inputresponses
struct InputResponseRequest: public std::variant<ElicitResult>
{
    public:
        using std::variant<ElicitResult>::variant;
        using std::variant<ElicitResult>::emplace;
        using std::variant<ElicitResult>::operator=;
};
struct InputResponseRequestSerialize: public ThorsAnvil::Serialize::SerializeVariant<InputResponseRequest>
{
    public:
        static void readCustom(ThorsAnvil::Serialize::DeSerializer& parent, ThorsAnvil::Serialize::ParserInterface& parser, InputResponseRequest& object)
        {
            ThorsAnvil::Serialize::DeSerializationForBlock<ThorsAnvil::Serialize::TraitType::Map, ElicitResult>     block{parent, parser};

            object.emplace<ElicitResult>(ElicitResult{});
            block.scanObject(std::get<ElicitResult>(object));
        }
};

using InputResponses = std::map<std::string, InputResponseRequest>;
using OptInputResponses = std::optional<InputResponses>;
}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::TextContent,                 text, annotations, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ImageContent,                data, mimeType, annotations, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::AudioContent,                data, mimeType, annotations, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ResourceLink,                icons, name, title, uri, description, mimeType, annotations, size, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::EmbeddedResource,            resource, annotations, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ElicitResult,                action, content);

ThorsAnvil_MakeTraitCustomSerialize(ThorsAnvil::Nisse::MCP::Data::InputResponseRequest, ThorsAnvil::Nisse::MCP::Data::InputResponseRequestSerialize);

ThorsAnvil_MakeEnumAlt(ThorsAnvil::Nisse::MCP::Data::ElicitResultAction,        "accept", "decline", "cancel");

#endif
