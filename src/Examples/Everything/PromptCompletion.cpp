#include "PromptCompletion.h"
#include "ServerIcons.h"
#include "Utility.h"

#include <string_view>
#include <format>
#include <ranges>

using namespace std::string_view_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/prompts/completions.ts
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

void PromptCompletion::execute(MCP::ServerType::PromptActionTransport& transport, MCP::Data::ArgumentValues const& arguments) const
{
    std::string_view department = getOrDefault(arguments, "department", ""sv);
    std::string_view name = getOrDefault(arguments, "name", ""sv);
    transport.sendResponse(std::initializer_list<MCP::Data::PromptMessage>
           {
                {MCP::Data::Role::user, MCP::Data::TextContent{.text = std::format("Please promote {} to the head of the {} team", name, department)}}
           });
}

bool PromptCompletion::complete(MCP::Data::PromptReference const& /*ref*/, MCP::Data::CompleteRequestParams& param, MCP::ActionTransport<MCP::Action::CompletionComplete>& transport)
{
    if (param.argument.name == "department") {
        auto filter = departments | std::views::keys | std::views::filter([&](auto const& d){return d.starts_with(param.argument.value);});
        transport.sendResponse(MCP::Data::CompleteResult{.resultType = MCP::Data::ResultType::complete, .completion = {.values = std::move(filter)}});
    }
    if (param.argument.name == "name") {
        std::vector<std::string> const& names = departments[param.context.value().arguments.value()["department"]];
        auto filter = names
                        | std::views::filter([&](std::string const& name){return name.starts_with(param.argument.value);});

        transport.sendResponse(MCP::Data::CompleteResult{.resultType = MCP::Data::ResultType::complete, .completion = {.values = std::move(filter)}});
    }
    return false;
}
