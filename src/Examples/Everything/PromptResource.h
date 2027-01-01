#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_PROMPTS_RESOURCE_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_PROMPTS_RESOURCE_H

#include "NisseMCP/ServerTypePrompt.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

class PromptResource: public MCP::ServerType::Prompt
{
    public:
        PromptResource();
        virtual void execute(MCP::ServerType::PromptActionTransport& transport, MCP::Data::ArgumentValues const& arguments, MCP::Data::InputResponses const&) const override;
        virtual bool hasCompletion() const override {return true;}
        virtual void complete(MCP::Data::PromptReference const&, MCP::Data::CompleteRequestParams&, MCP::ServerType::CompletionActionTransport&) override;
};

#endif
