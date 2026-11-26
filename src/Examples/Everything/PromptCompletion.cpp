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
    : departments{{"Engineering", {"Alice", "Bob", "Charlie"}},
                  {"Sales",       {"David", "Eve", "Frank"}},
                  {"Marketing",   {"Grace", "Henry", "Iris"}},
                  {"Support",     {"John", "Kim", "Lee"}}
                 }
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

bool PromptCompletion::complete(MCP::Data::PromptReference const& /*ref*/, MCP::Data::CompleteRequestParams& param, MCP::ActionTransport<MCP::Action::CompletionComplete>& transport)
{
    if (param.argument.name == "department") {
        std::vector<std::string>    result;
        for (auto const& d: departments) {
            if (d.first.starts_with(param.argument.value)) {
                result.emplace_back(d.first);
            }
        }
        transport.sendResponse(MCP::Data::CompleteResult{.resultType = MCP::Data::ResultType::complete, .completion = {.values = result}});
    }
    if (param.argument.name == "name") {
        std::vector<std::string>    result = departments[param.context.value().arguments.value()["department"]];
        transport.sendResponse(MCP::Data::CompleteResult{.resultType = MCP::Data::ResultType::complete, .completion = {.values = result}});
    }
    return false;
}
