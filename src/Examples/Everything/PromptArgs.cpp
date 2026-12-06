#include "PromptArgs.h"
#include "Utility.h"
#include "ServerIcons.h"
#include "NisseMCP/DataPrompt.h"

#include <initializer_list>
#include <string>
#include <string_view>
#include <format>

using namespace std::string_view_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/prompts/args.ts
PromptArgs::PromptArgs()
{
    name = "args-prompt";
    title = "Arguments Prompt";
    description = "A prompt with two arguments, one required and one optional";
    icons = promptIcons;

    arguments = {
                    {.name = "city", .description = "Name of the city", .required = true},
                    {.name = "state", .description = "Name of the state", .required = false}
                };
}

void PromptArgs::execute(MCP::ServerType::PromptActionTransport& transport, MCP::Data::ArgumentValues const& arguments) const
{
    std::string_view city  = getOrDefault(arguments, "city", ""sv);
    std::string_view state = getOrDefault(arguments, "state", ""sv);
    std::string location = state.empty() ? std::string{city} : std::format("{}, {}", city, state);
    transport.sendResponse(std::initializer_list<MCP::Data::PromptMessage>
           {
                {MCP::Data::Role::user, MCP::Data::TextContent{.text = std::format("What's weather in {}?", location)}}
           });
}
