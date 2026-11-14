#include "PromptArgs.h"
#include "NisseMCP/JsonCommon.h"
#include "ThorsCrypto/base64.h"

using namespace std::string_view_literals;

std::string_view constexpr lightThemeStroke = "#1F2937"sv;  /** Stroke colour of the variant drawn for a light background. */
std::string_view constexpr darkThemeStroke  = "#F9FAFB"sv;  /** Stroke colour of the variant drawn for a dark background. */

std::string base64Encode(std::string_view bytes)
{
    return std::string(ThorsAnvil::Crypto::make_encode64(std::begin(bytes)), ThorsAnvil::Crypto::make_encode64(std::end(bytes)));
}

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/server/icons.ts#L29C42-L36C44
MCP::Json::Icons themedIcons(std::string_view glyph)
{
    static constexpr std::array<std::pair<MCP::Json::Theme, std::string_view>, 2> themes
    {{
        {MCP::Json::Theme::light, lightThemeStroke},
        {MCP::Json::Theme::dark,  darkThemeStroke},
     }
    };

    auto toIcon = [glyph](auto const& entry) -> MCP::Json::Icon
    {
        auto const& [theme, stroke] = entry;          // destructuring ([theme, stroke])

        std::string svg = std::format(
                R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" )"
                R"(fill="none" stroke="{}" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">)"
                "{}</svg>",
                stroke, glyph);

        return MCP::Json::Icon{
                                .src      = "data:image/svg+xml;base64," + base64Encode(svg),
                                .mimeType = "image/svg+xml",
                                .sizes    = {{"any"}},
                                .theme    = theme,
                              };
    };

    auto view = themes | std::views::transform(toIcon);
    return {view.begin(), view.end()};
}

const MCP::Json::Icons promptIcons = themedIcons(R"(<path d="M4 5h16v11H9l-5 4z"/><path d="M8 9h8M8 12h5"/>)");
