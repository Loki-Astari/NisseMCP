#include "ServerIcons.h"
#include "Utility.h"

#include <string_view>
#include <array>
#include <format>
#include <algorithm>

using namespace std::string_view_literals;

std::string_view constexpr lightThemeStroke = "#1F2937"sv;  /** Stroke colour of the variant drawn for a light background. */
std::string_view constexpr darkThemeStroke  = "#F9FAFB"sv;  /** Stroke colour of the variant drawn for a dark background. */


// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/server/icons.ts#L29C42-L36C44
MCP::Data::Icons themedIcons(std::string_view glyph)
{
    static constexpr std::array<std::pair<MCP::Data::Theme, std::string_view>, 2> themes
    {{
        {MCP::Data::Theme::Light, lightThemeStroke},
        {MCP::Data::Theme::Dark,  darkThemeStroke},
     }
    };

    auto toIcon = [glyph](auto const& entry) -> MCP::Data::Icon
    {
        auto const& [theme, stroke] = entry;          // destructuring ([theme, stroke])

        std::string svg = std::format(
                R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" )"
                R"(fill="none" stroke="{}" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">)"
                "{}</svg>",
                stroke, glyph);

        return MCP::Data::Icon{
                                .src      = "data:image/svg+xml;base64," + base64Encode(svg),
                                .mimeType = "image/svg+xml",
                                .sizes    = {{"any"}},
                                .theme    = theme,
                              };
    };

    auto view = themes | std::views::transform(toIcon);
    return {view.begin(), view.end()};
}

const MCP::Data::Icons promptIcons = themedIcons(R"(<path d="M4 5h16v11H9l-5 4z"/><path d="M8 9h8M8 12h5"/>)");
const MCP::Data::Icons toolIcons = themedIcons(R"(<path d="M14.7 6.3a4 4 0 0 0-5.4 5.4L3 18l3 3 6.3-6.3a4 4 0 0 0 5.4-5.4l-2.5 2.5-2.4-.6-.6-2.4z"/>)");
const MCP::Data::Icons resourceIcons = themedIcons(R"(<path d="M6 3h8l4 4v14H6z"/><path d="M14 3v4h4M9 12h6M9 16h6"/>)");
const MCP::Data::Icons resourceTemplateIcons = themedIcons(R"(<path d="M6 3h8l4 4v14H6z"/><path d="M14 3v4h4"/><path d="M10.5 11c-1 0-1 .8-1 1.5s0 1.5-1 1.5c1 0 1 .8 1 1.5s0 1.5 1 1.5"/><path d="M13.5 11c1 0 1 .8 1 1.5s0 1.5 1 1.5c-1 0-1 .8-1 1.5s0 1.5-1 1.5"/>)");
