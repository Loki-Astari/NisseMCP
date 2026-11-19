#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_PROMPTS_RESOURCE_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_PROMPTS_RESOURCE_H

#include "NisseMCP/Server.h"
namespace MCP = ThorsAnvil::Nisse::MCP;

class PromptResource: public MCP::ServerType::Prompt
{
    public:
        PromptResource();
        virtual MCP::Json::PromptMessages execute(MCP::Json::ArgumentValues const& arguments) const override;
};

#endif
