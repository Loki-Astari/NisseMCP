#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_PROMPTS_RESOURCE_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_PROMPTS_RESOURCE_H

#include "NisseMCP/ServerInterface.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

class PromptResource: public MCP::ServerType::Prompt
{
    public:
        PromptResource();
        virtual void execute(MCP::Data::ArgumentValues const& arguments, MCP::ServerType::PromptActionTransport& transport) const override;
};

#endif
