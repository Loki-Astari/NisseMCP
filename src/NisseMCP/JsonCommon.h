#ifndef THORSANVIL_NISSE_MCP_JSON_COMMON_H
#define THORSANVIL_NISSE_MCP_JSON_COMMON_H

#include "Common.h"
#include "ThorSerialize/Traits.h"

namespace ThorsAnvil::Nisse::MCP::Json
{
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

}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::Icon, src, mimeType, sizes, theme);

#endif
