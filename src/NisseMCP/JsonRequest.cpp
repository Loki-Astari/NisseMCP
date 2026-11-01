#include "JsonDiscovery.h"
#include "JsonPrompt.h"

std::string const ThorsAnvil::Nisse::MCP::Json::RequestDiscovery::method            = "server/discover";
std::string const ThorsAnvil::Nisse::MCP::Json::RequestPromptList::method           = "prompts/list";
std::string const ThorsAnvil::Nisse::MCP::Json::RequestPrompt::method               = "prompts/get";
std::string const ThorsAnvil::Nisse::MCP::Json::NotificationListChanged::method     = "notifications/prompts/list_changed";
