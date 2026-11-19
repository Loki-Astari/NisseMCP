#include "JsonDiscovery.h"
#include "JsonPrompt.h"
#include "JsonTool.h"
#include "JsonResource.h"

std::string const ThorsAnvil::Nisse::MCP::Json::DiscoverRequest::method                 = "server/discover";
std::string const ThorsAnvil::Nisse::MCP::Json::PromptList::method                      = "prompts/list";
std::string const ThorsAnvil::Nisse::MCP::Json::PromptGet::method                       = "prompts/get";
std::string const ThorsAnvil::Nisse::MCP::Json::PromptListChangedNotification::method   = "notifications/prompts/list_changed";
std::string const ThorsAnvil::Nisse::MCP::Json::ResourceList::method                    = "resources/list";
std::string const ThorsAnvil::Nisse::MCP::Json::ResourceRead::method                    = "resources/read";
std::string const ThorsAnvil::Nisse::MCP::Json::ResourceTemplatesList::method           = "resources/templates/list";
std::string const ThorsAnvil::Nisse::MCP::Json::ResourceListChangedNotification::method = "notifications/resources/list_changed";
std::string const ThorsAnvil::Nisse::MCP::Json::SubscriptionsListen::method             = "subscriptions/listen";
std::string const ThorsAnvil::Nisse::MCP::Json::ToolList::method                        = "tools/list";
std::string const ThorsAnvil::Nisse::MCP::Json::ToolCall::method                        = "tools/call";

using namespace std::string_view_literals;
std::array<std::string_view, 2> ThorsAnvil::Nisse::MCP::Json::resourceContentTypeDefaultMimeType {"text/plain"sv, "application/octet-stream"sv};
