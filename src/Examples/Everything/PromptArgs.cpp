#include "PromptArgs.h"
#include "Utility.h"
#include "ServerIcons.h"
#include "NisseMCP/JsonCommon.h"

using namespace std::string_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/prompts/args.ts
PromptArgs::PromptArgs()
{
    name = "args-prompt";
    title = "Arguments Prompt";
    description = "A prompt with two arguments, one required and one optional";
    icons = promptIcons;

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
