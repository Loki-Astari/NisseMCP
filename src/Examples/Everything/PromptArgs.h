#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_PROMPTS_ARGS_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_PROMPTS_ARGS_H

#include "NisseMCP/ServerTypePrompt.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

class PromptArgs: public MCP::ServerType::Prompt
{
    public:
        PromptArgs();
        virtual void execute(MCP::ServerType::PromptActionTransport& transport, MCP::Data::ArgumentValues const& arguments, MCP::Data::InputResponses const&) const override;
};

#endif
