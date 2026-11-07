#include "JsonDiscovery.h"
#include "JsonPrompt.h"
#include "JsonResource.h"

std::string const ThorsAnvil::Nisse::MCP::Json::DiscoverRequest::method                 = "server/discover";
std::string const ThorsAnvil::Nisse::MCP::Json::PromptList::method                      = "prompts/list";
std::string const ThorsAnvil::Nisse::MCP::Json::PromptGet::method                       = "prompts/get";
std::string const ThorsAnvil::Nisse::MCP::Json::PromptListChangedNotification::method   = "notifications/prompts/list_changed";
std::string const ThorsAnvil::Nisse::MCP::Json::ListResourcesRequest::method            = "resources/list";
std::string const ThorsAnvil::Nisse::MCP::Json::ReadResourceRequest::method             = "resources/read";
std::string const ThorsAnvil::Nisse::MCP::Json::ListResourceTemplatesRequest::method    = "resources/templates/list";
std::string const ThorsAnvil::Nisse::MCP::Json::ResourceListChangedNotification::method = "notifications/resources/list_changed";
std::string const ThorsAnvil::Nisse::MCP::Json::SubscriptionsListenRequest::method      = "subscriptions/listen";
