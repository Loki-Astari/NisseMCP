#include "WeatherServer.h"

#include <chrono>

WeatherServer::WeatherServer(ThorsAnvil::Nisse::MCP::Transport& transport)
    : Server(ThorsAnvil::Nisse::MCP::ServerConfigBuilder{}
            .name("Weather")
            .version("1.0.0")
            .instructions("This server provides weather and resource utilities.")
            .addSupportedVersion(ThorsAnvil::Nisse::MCP::Version::v2026_07_28)
            .setTTL(std::chrono::hours{1})
            .build(),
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
        ThorsAnvil::Nisse::MCP::Data::PromptArgument{.name = "destination", /*.type = "string",*/ .required = true},
        ThorsAnvil::Nisse::MCP::Data::PromptArgument{.name = "duration",    /*.type = "number",*/ .description = "days"},
        ThorsAnvil::Nisse::MCP::Data::PromptArgument{.name = "budget",      /*.type = "number",*/ .required = false},
        ThorsAnvil::Nisse::MCP::Data::PromptArgument{.name = "interest",    /*.type = "array",*/  /*.items = {.type = "string"}*/}
    };
}

void PlanVacationPrompt::execute(ThorsAnvil::Nisse::MCP::ServerType::PromptActionTransport& transport, ThorsAnvil::Nisse::MCP::Data::ArgumentValues const& /*arguments*/, ThorsAnvil::Nisse::MCP::Data::InputResponses const&) const
{
    using ThorsAnvil::Nisse::MCP::Data::Role;
    using ThorsAnvil::Nisse::MCP::Data::TextContent;
    using ThorsAnvil::Nisse::MCP::Data::AudioContent;
    using ThorsAnvil::Nisse::MCP::Data::ResourceLink;
    using ThorsAnvil::Nisse::MCP::Data::EmbeddedResource;

    transport.sendResponse(std::initializer_list<ThorsAnvil::Nisse::MCP::Data::PromptMessage>
             {
                {.role = Role::User,      .content = TextContent{.text = "Some Text"}},
                {.role = Role::Assistant, .content = AudioContent{.data = "Some Data", .mimeType = "audio/hi"}},
                {.role = Role::User,      .content = ResourceLink{.name = "fred", .uri = "http://resource.com/stuff", .description ="fred thinks", .mimeType = "text/url"}},
                {.role = Role::Assistant, .content = EmbeddedResource{.resource = {ThorsAnvil::Nisse::MCP::Data::ResourceContentType::Text, "https://resource.com/other", "text/other", "More text"}}}
             });
}
