#include "JsonDiscovery.h"
#include "JsonPrompt.h"

std::string const ThorsAnvil::Nisse::MCP::Json::DiscoverRequest::method                 = "server/discover";
std::string const ThorsAnvil::Nisse::MCP::Json::PromptList::method                      = "prompts/list";
std::string const ThorsAnvil::Nisse::MCP::Json::PromptGet::method                       = "prompts/get";
std::string const ThorsAnvil::Nisse::MCP::Json::PromptListChangedNotification::method   = "notifications/prompts/list_changed";
