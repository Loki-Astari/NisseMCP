#ifndef THORSANVIL_NISSE_MCP_ACTION_PROMPT_H
#define THORSANVIL_NISSE_MCP_ACTION_PROMPT_H

#include "NisseMCPConfig.h"
#include "DataPrompt.h"

#include <string>

namespace ThorsAnvil::Nisse::MCP::Action
{

// https://modelcontextprotocol.io/specification/2026-07-28/schema#prompts%2Flist
struct PromptList
{
    static std::string const method;
    using Request           = Data::PaginatedRequestParams;
    using Response          = Data::ListPromptsResult;
    using ClientResponse    = Data::ListPromptsResultDecode;
    using List              = Data::Prompt;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#prompts%2Fget
struct PromptGet
{
    static std::string const method;
    using Request           = Data::GetPromptRequestParams;
    using Response          = Data::GetPromptResult;   // or InputRequiredResult
    using ClientResponse    = Data::GetPromptResultDecode;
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
