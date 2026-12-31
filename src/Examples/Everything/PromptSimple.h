#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_PROMPTS_SIMPLE_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_PROMPTS_SIMPLE_H

#include "NisseMCP/ServerTypePrompt.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

class PromptSimple: public MCP::ServerType::Prompt
{
    public:
        PromptSimple();
        virtual void execute(MCP::ServerType::PromptActionTransport& transport, MCP::Data::ArgumentValues const& arguments, MCP::Data::InputResponses const&) const override;
};

#endif
