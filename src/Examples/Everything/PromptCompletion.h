#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_PROMPTS_COMPLETION_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_PROMPTS_COMPLETION_H

#include "NisseMCP/Server.h"
namespace MCP = ThorsAnvil::Nisse::MCP;

class PromptCompletion: public MCP::ServerType::Prompt
{
    public:
        PromptCompletion();
        virtual MCP::Json::PromptMessages execute(MCP::Json::ArgumentValues const& arguments) const override;
};

#endif
