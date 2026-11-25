#include "PromptCompletion.h"
#include "ServerIcons.h"
#include "Utility.h"

#include <string_view>
#include <format>

using namespace std::string_view_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/prompts/completions.ts
//   TODO: This Prompt is supposed to support completions.
//         This is not implemented yet so need to comeback to finish that bit off.
PromptCompletion::PromptCompletion()
{
    name = "completable-prompt";
    title = "Team Management";
    description = "First argument choice narrows values for second argument.";
    icons = promptIcons;

    arguments = {
                    {.name = "department", .description = "Choose the department", .required = true},
                    {.name = "name", .description = "Choose a team member to lead the selected department.", .required = true}
                };
}

MCP::Data::PromptMessages PromptCompletion::execute(MCP::Data::ArgumentValues const& arguments) const
{
    std::string_view department = getOrDefault(arguments, "department", ""sv);
    std::string_view name = getOrDefault(arguments, "name", ""sv);
    return {
                {MCP::Data::Role::user, MCP::Data::TextContent{.text = std::format("Please promote {} to the head of the {} team", name, department)}}
           };
}
