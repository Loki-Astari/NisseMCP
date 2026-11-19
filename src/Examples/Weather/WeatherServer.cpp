#include "WeatherServer.h"
#include <chrono>
#include "NisseMCP/JsonDiscovery.h"
#include "NisseMCP/JsonPrompt.h"
#include "NisseMCP/Server.h"

WeatherServer::WeatherServer(ThorsAnvil::Nisse::MCP::Transport& transport)
    : Server(ThorsAnvil::Nisse::MCP::ServerArgs{"Weather", "1.0.0", "This server provides weather and resource utilities."}
            .addSupportedVersion(ThorsAnvil::Nisse::MCP::Version::v2026_07_28)
            .setTTL(std::chrono::hours{1}),
            transport)
{
    addPrompt(planVacation);
}

PlanVacationPrompt::PlanVacationPrompt()
{
    name        = "plan-vacation";
    title       = "Plan a vacation";
    description = "Guide through vacation planning process";
    //icons;
    arguments   =
    {
        ThorsAnvil::Nisse::MCP::Json::PromptArgument{.name = "destination", /*.type = "string",*/ .required = true},
        ThorsAnvil::Nisse::MCP::Json::PromptArgument{.name = "duration",    /*.type = "number",*/ .description = "days"},
        ThorsAnvil::Nisse::MCP::Json::PromptArgument{.name = "budget",      /*.type = "number",*/ .required = false},
        ThorsAnvil::Nisse::MCP::Json::PromptArgument{.name = "interest",    /*.type = "array",*/  /*.items = {.type = "string"}*/}
    };
}

ThorsAnvil::Nisse::MCP::Json::PromptMessages PlanVacationPrompt::execute(ThorsAnvil::Nisse::MCP::Json::ArgumentValues const& /*arguments*/) const
{
    using ThorsAnvil::Nisse::MCP::Json::Role;
    using ThorsAnvil::Nisse::MCP::Json::TextContent;
    using ThorsAnvil::Nisse::MCP::Json::AudioContent;
    using ThorsAnvil::Nisse::MCP::Json::ResourceLink;
    using ThorsAnvil::Nisse::MCP::Json::EmbeddedResource;

      return {
                {.role = Role::user,      .content = TextContent{.text = "Some Text"}},
                {.role = Role::assistant, .content = AudioContent{.data = "Some Data", .mimeType = "audio/hi"}},
                {.role = Role::user,      .content = ResourceLink{.name = "fred", .uri = "http://resource.com/stuff", .description ="fred thinks", .mimeType = "text/url"}},
                {.role = Role::assistant, .content = EmbeddedResource{.resource = {.uri = "https://resource.com/other", .mimeType = "text/other", .text = "More text"}}}
             };
}
