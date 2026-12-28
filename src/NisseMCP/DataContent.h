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

// ---------------------------------------------------------------------------------------------------------
// =========================================================================================================
// ---------------------------------------------------------------------------------------------------------
// https://modelcontextprotocol.io/specification/2026-07-28/schema#elicitresult
enum ElicitResultAction {Accept, Decline, Cancel};
struct ElicitResult
{
    ElicitResultAction      action;
    OptMapPODValue          content;
};

// ---------------------------------------------------------------------------------------------------------
// =========================================================================================================
// ---------------------------------------------------------------------------------------------------------
// https://modelcontextprotocol.io/specification/2026-07-28/schema#createmessageresult
struct CreateMessageResult {};

// ---------------------------------------------------------------------------------------------------------
// =========================================================================================================
// ---------------------------------------------------------------------------------------------------------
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
        static void readCustom(ThorsAnvil::Serialize::DeSerializer& /*parent*/, ThorsAnvil::Serialize::ParserInterface& parser, InputResponseRequest& /*object*/)
        {
            std::streampos                     pos    = parser.tellg();
            ThorsAnvil::Serialize::ParserToken token1 = parser.getToken();
            ThorsAnvil::Serialize::ParserToken token2 = parser.getToken();
            std::string_view                   key    = parser.getKey();

            parser.pushBackToken(token2);
            parser.pushBackToken(token1);
            parser.seekg(pos);

            if (token1 != ThorsAnvil::Serialize::ParserToken::MapStart || token2 != ThorsAnvil::Serialize::ParserToken::Key) {
                throw std::runtime_error("Not MAP: Can't detect what the underlying object is");
            }

            if (key == "action") {
                //readCustomObject<ElicitResult>(parent, parser, object);
            }
            else if (key == "model" || key == "stopReason" || key == "role" || key == "_meta") {
                //readCustomObject<CreateMessageResult>(parent, parser, object);
            }
            else {
                throw std::runtime_error("Unknown Field: Can't detect what the underlying object is");
            }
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

// ---------------------------------------------------------------------------------------------------------
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ElicitResult,                action, content);

// ---------------------------------------------------------------------------------------------------------
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::CreateMessageResult);

// ---------------------------------------------------------------------------------------------------------
ThorsAnvil_MakeTraitCustomSerialize(ThorsAnvil::Nisse::MCP::Data::InputResponseRequest, ThorsAnvil::Nisse::MCP::Data::InputResponseRequestSerialize);

ThorsAnvil_MakeEnumAlt(ThorsAnvil::Nisse::MCP::Data::ElicitResultAction,        "accept", "decline", "cancel");

#endif
