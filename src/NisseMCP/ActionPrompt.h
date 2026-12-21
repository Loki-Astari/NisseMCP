#ifndef THORSANVIL_NISSE_MCP_ACTION_PROMPT_H
#define THORSANVIL_NISSE_MCP_ACTION_PROMPT_H

#include "NisseMCPConfig.h"
#include "DataPrompt.h"
#include "DataInput.h"

#include <string>
#include <variant>

namespace ThorsAnvil::Nisse::MCP::Action
{

// https://modelcontextprotocol.io/specification/2026-07-28/schema#prompts%2Flist
struct PromptList
{
    static std::string const method;
    using Request           = Data::PaginatedRequestParams;
    using Response          = Data::ListPromptsResultOut;
    using ClientResponse    = Data::ListPromptsResultIn;
    using List              = Data::Prompt;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#prompts%2Fget
struct PromptGet
{
    static std::string const method;
    using Request           = Data::GetPromptRequestParams;
    using Response          = std::variant<Data::GetPromptResultOut, Data::InputRequiredResult>;
    using ClientResponse    = std::variant<Data::GetPromptResultIn,  Data::InputRequiredResult>;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#notifications%2Fprompts%2Flist_changed
struct PromptListChangedNotification
{
    static std::string const method;
    using Request           = Data::NotificationParams;
    // Notification no response
};

}

#endif
