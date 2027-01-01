#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_WEATHER_SERVER_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_WEATHER_SERVER_H

#include "NisseMCP/Server.h"

class PlanVacationPrompt: public ThorsAnvil::Nisse::MCP::ServerType::Prompt
{
    public:
        PlanVacationPrompt();
        virtual void execute(ThorsAnvil::Nisse::MCP::ServerType::PromptActionTransport& transport, ThorsAnvil::Nisse::MCP::Data::ArgumentValues const& arguments, ThorsAnvil::Nisse::MCP::Data::InputResponses const&) const override;
};

class WeatherServer: public ThorsAnvil::Nisse::MCP::Server
{
    PlanVacationPrompt      planVacation;
    public:
        WeatherServer(ThorsAnvil::Nisse::MCP::Transport& transport);
};

#endif
