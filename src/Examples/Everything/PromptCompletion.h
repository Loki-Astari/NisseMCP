#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_PROMPTS_COMPLETION_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_PROMPTS_COMPLETION_H

#include "NisseMCP/ServerTypePrompt.h"
#include "NisseMCP/ActionCompletion.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

class PromptCompletion: public MCP::ServerType::Prompt
{
    std::map<std::string, std::vector<std::string>>     departments;
    public:
        PromptCompletion();
        virtual void execute(MCP::ServerType::PromptActionTransport& transport, MCP::Data::ArgumentValues const& arguments, MCP::Data::InputResponses const&) const override;
        virtual bool hasCompletion() const override {return true;}
        virtual void complete(MCP::Data::PromptReference const& ref, MCP::Data::CompleteRequestParams& param, MCP::ServerType::CompletionActionTransport& transport) override;
};

#endif
