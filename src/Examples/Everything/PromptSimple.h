#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_PROMPTS_SIMPLE_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_PROMPTS_SIMPLE_H

#include "NisseMCP/Server.h"
namespace MCP = ThorsAnvil::Nisse::MCP;

class PromptSimple: public MCP::ServerType::Prompt
{
    public:
        PromptSimple();
        virtual MCP::Json::PromptMessages execute(MCP::Json::ArgumentValues const& arguments) const override;
};

#endif
