#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_PROMPTS_SIMPLE_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_PROMPTS_SIMPLE_H

#include "NisseMCP/ServerInterface.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

class PromptSimple: public MCP::ServerType::Prompt
{
    public:
        PromptSimple();
        virtual MCP::Data::PromptMessages execute(MCP::Data::ArgumentValues const& arguments) const override;
};

#endif
