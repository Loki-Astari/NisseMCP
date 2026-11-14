#include "PromptCompletion.h"
#include "ServerIcons.h"
#include "Utility.h"
#include "NisseMCP/JsonCommon.h"

using namespace std::string_literals;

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
                    {.name = "department", .description = "Choose the department"},
                    {.name = "name", .description = "Choose a team member to lead the selected department."}
                };
}

MCP::Json::PromptMessages PromptCompletion::execute(MCP::Json::ArgumentValues const& arguments)
{
    static std::string constexpr locationDefault = "London"s;
    std::string_view name = getOrDefault(arguments, "location", locationDefault);
    std::string_view department = getOrDefault(arguments, "location", locationDefault);
    return {
                {MCP::Json::Role::user, MCP::Json::TextContent{.text = std::format("Please promote {} to the head of the {} team", name, department)}}
           };
}
