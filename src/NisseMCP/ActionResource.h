#ifndef THORSANVIL_NISSE_MCP_ACTION_RESOURCE_H
#define THORSANVIL_NISSE_MCP_ACTION_RESOURCE_H

#include "NisseMCPConfig.h"
#include "DataResource.h"

#include <string>

namespace ThorsAnvil::Nisse::MCP::Action
{

// https://modelcontextprotocol.io/specification/2026-07-28/schema#resources%2Flist
struct ResourceList
{
    static std::string const method;
    using Request           = Data::PaginatedRequestParams;
    using Response          = Data::ListResourcesResult;
    using ClientResponse    = Data::ListResourcesResultDecode;
    using List              = Data::Resource;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#resources%2Fread
struct ResourceRead
{
    static std::string const method;
    using Request           = Data::ReadResourceRequestParams;
    using Response          = Data::ReadResourceResult; // or InputRequiredResult
    using ClientResponse    = Data::ReadResourceResultDecode; // or InputRequiredResult
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#resources%2Ftemplates%2Flist
struct ResourceTemplatesList
{
    static std::string const method;
    using Request           = Data::PaginatedRequestParams;
    using Response          = Data::ListResourceTemplatesResult;
    using ClientResponse    = Data::ListResourceTemplatesResultDecode;
    using List              = Data::Resource;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#notifications%2Fresources%2Flist_changed
struct ResourceListChangedNotification
{
    static std::string const method;
    using Request           = Data::NotificationParams;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#subscriptionslistenrequest
struct SubscriptionsListen
{
    static std::string const method;
    using Request           = Data::SubscriptionsListenRequestParams;
    using Response          = Data::SubscriptionsListenResult;
};

}

#endif
