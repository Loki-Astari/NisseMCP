#ifndef THORSANVIL_NISSE_MCP_JSON_RESOURCE_H
#define THORSANVIL_NISSE_MCP_JSON_RESOURCE_H

#include "NisseMCPConfig.h"
#include "JsonCommon.h"
#include "ThorSerialize/Traits.h"

namespace ThorsAnvil::Nisse::MCP::Json
{

// https://modelcontextprotocol.io/specification/2026-07-28/schema#resource
struct Resource
{
    OptIcons                    icons;
    std::string                 name;
    OptString                   title;
    std::string                 uri;
    OptString                   description;
    OptString                   mimeType;
    OptAnnotations              annotations;
    OptLong                     size;
    OptMetaObject /*veraoff*/   _meta;
};
using Resources = std::vector<Resource>;
using RefResources = std::vector<std::reference_wrapper<Resource>>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#listresourcesresult
struct ListResourcesResult
{
    RefResources                resources;
    ResultType                  resultType;
    OptString                   nextCursor;
    CacheScope                  cacheScope;
    long                        ttlMs;
    OptResultMetaObject         _meta;
    // TODO [key: string]: unknown;
};
struct ListResourcesResultDecode
{
    Resources                   resources;
    ResultType                  resultType;
    OptString                   nextCursor;
    CacheScope                  cacheScope;
    long                        ttlMs;
    OptResultMetaObject         _meta;
    // TODO [key: string]: unknown;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#readresourcerequestparams
struct ReadResourceRequestParams
{
    RequestMetaObject           _meta;
    OptInputResponses           inputResponses;
    OptString                   requestState;
    std::string                 uri;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#readresourceresult
struct ReadResourceResult
{
    OptResultMetaObject         _meta;
    ResultType                  resultType;
    long                        ttlMs;
    CacheScope                  cacheScope;
    TextBlobResourceContents    contents;
    // TODO [key: string]: unknown;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#resourcetemplate
struct ResourceTemplate
{
    OptIcons                    icons;
    std::string                 name;
    OptString                   title;
    std::string                 uriTemplate;
    OptString                   description;
    OptString                   mimeType;
    OptAnnotations              annotations;
    OptMetaObject               _meta;
};
using ResourceTemplates = std::vector<ResourceTemplate>;
using RefResourceTemplates = std::vector<std::reference_wrapper<ResourceTemplate>>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#listresourcetemplatesresult
struct ListResourceTemplatesResult
{
    RefResourceTemplates        resourceTemplates;
    ResultType                  resultType;
    OptString                   nextCursor;
    CacheScope                  cacheScope;
    long                        ttlMs;
    OptResultMetaObject         _meta;
    // TODO [key: string]: unknown;
};
struct ListResourceTemplatesResultDecode
{
    ResourceTemplates           resourceTemplates;
    ResultType                  resultType;
    OptString                   nextCursor;
    CacheScope                  cacheScope;
    long                        ttlMs;
    OptResultMetaObject         _meta;
    // TODO [key: string]: unknown;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#subscriptionfilter
struct SubscriptionFilter
{
    OptBool                     toolsListChanged;
    OptBool                     promptsListChanged;
    OptBool                     resourcesListChanged;
    OptStrings                  resourceSubscriptions;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#subscriptionslistenrequestparams
struct SubscriptionsListenRequestParams
{
    RequestMetaObject           _meta;
    SubscriptionFilter          notifications;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#subscriptionslistenresultmetaobject
struct SubscriptionsListenResultMetaObject
{
    Implementation              serverInfo;     // “io.modelcontextprotocol/serverInfo”?: Implementation;
    RequestId                   subscriptionId; // “io.modelcontextprotocol/subscriptionId”: RequestId;
    // TODO [key: string]: unknown;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#subscriptionslistenresult
struct SubscriptionsListenResult
{
    ResultType                  resultType;
    SubscriptionsListenResultMetaObject _meta;
    // TODO [key: string]: unknown;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#resources%2Flist
struct ResourceList
{
    static std::string const method;
    using Request           = PaginatedRequestParams;
    using Response          = ListResourcesResult;
    using ClientResponse    = ListResourcesResultDecode;
    using List              = Resource;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#resources%2Fread
struct ResourceRead
{
    static std::string const method;
    using Request           = ReadResourceRequestParams;
    using Response          = ReadResourceResult; // or InputRequiredResult
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#resources%2Ftemplates%2Flist
struct ResourceTemplatesList
{
    static std::string const method;
    using Request           = PaginatedRequestParams;
    using Response          = ListResourceTemplatesResult;
    using ClientResponse    = ListResourceTemplatesResultDecode;
    using List              = ResourceTemplate;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#notifications%2Fresources%2Flist_changed
struct ResourceListChangedNotification
{
    static std::string const method;
    using Request           = NotificationParams;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#subscriptionslistenrequest
struct SubscriptionsListen
{
    static std::string const method;
    using Request           = SubscriptionsListenRequestParams;
    using Response          = SubscriptionsListenResult;
};

}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::Resource,                            icons, name, title, uri, description, mimeType, annotations, size, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ListResourcesResult,                 _meta, resultType, nextCursor, ttlMs, cacheScope, resources);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ListResourcesResultDecode,           _meta, resultType, nextCursor, ttlMs, cacheScope, resources);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ReadResourceRequestParams,           _meta, inputResponses, requestState, uri);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ReadResourceResult,                  _meta, resultType, ttlMs, cacheScope, contents);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ResourceTemplate,                    icons, name, title, uriTemplate, description, mimeType, annotations, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ListResourceTemplatesResult,         _meta, resultType, nextCursor, ttlMs, cacheScope, resourceTemplates);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::ListResourceTemplatesResultDecode,   _meta, resultType, nextCursor, ttlMs, cacheScope, resourceTemplates);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::SubscriptionFilter,                  toolsListChanged, promptsListChanged, resourcesListChanged, resourceSubscriptions);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::SubscriptionsListenRequestParams,    _meta, notifications);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::SubscriptionsListenResultMetaObject, serverInfo, subscriptionId);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Json::SubscriptionsListenResult,           resultType, _meta);

ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Json::SubscriptionsListenResultMetaObject, {"serverInfo", "io.modelcontextprotocol/serverInfo"}, {"subscriptionId", "io.modelcontextprotocol/subscriptionId"});

#endif
