#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_PROMPTS_COMPLETION_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_PROMPTS_COMPLETION_H

#include "NisseMCP/ServerInterface.h"
#include "NisseMCP/ActionCompletion.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

class PromptCompletion: public MCP::ServerType::Prompt
{
    std::map<std::string, std::vector<std::string>>     departments;
    public:
        PromptCompletion();
        virtual MCP::Data::PromptMessages execute(MCP::Data::ArgumentValues const& arguments) const override;
        virtual bool                 hasCompletion() const override {return true;}
        virtual bool                 complete(MCP::Data::PromptReference const&, MCP::Data::CompleteRequestParams&, MCP::ActionTransport<MCP::Action::CompletionComplete>&) override;
};

#endif
