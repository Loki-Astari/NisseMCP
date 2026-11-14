#include "PromptArgs.h"
#include "NisseMCP/JsonCommon.h"
#include "ThorsCrypto/base64.h"

using namespace std::string_view_literals;
using namespace std::string_literals;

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

template<typename Map, typename Key>
auto getOrDefault(Map const& m, Key const& k, typename Map::mapped_type const& defaultValue) -> typename Map::mapped_type const&
{
    auto find = m.find(k);
    if (find != std::end(m)) {
        return find->second;
    }
    return defaultValue;
}

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/prompts/args.ts
PromptArgs::PromptArgs()
{
    name = "args-prompt";
    title = "Arguments Prompt";
    description = "A prompt with two arguments, one required and one optional";
    icons = themedIcons(R"(<path d="M4 5h16v11H9l-5 4z"/><path d="M8 9h8M8 12h5"/>)");

    arguments = {
                    {.name = "city", .description = "Name of the city"},
                    {.name = "state", .description = "Name of the state", .required = false}
                };
}

MCP::Json::PromptMessages PromptArgs::execute(MCP::Json::ArgumentValues const& arguments)
{
    static std::string constexpr locationDefault = "London"s;
    std::string_view location = getOrDefault(arguments, "location", locationDefault);
    return {
                {MCP::Json::Role::user, MCP::Json::TextContent{.text = std::format("What's weather in {}?", location)}}
           };
}
