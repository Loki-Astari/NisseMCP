#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_PROMPTS_ARGS_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_PROMPTS_ARGS_H

#include "NisseMCP/Server.h"
namespace MCP = ThorsAnvil::Nisse::MCP;

class PromptArgs: public MCP::ServerType::Prompt
{
    public:
        PromptArgs();
        virtual MCP::Json::PromptMessages execute(MCP::Json::ArgumentValues const& arguments) const override;
};

#endif
