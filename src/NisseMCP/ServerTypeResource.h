#ifndef THORSANVIL_NISSE_MCP_RESOURCE_INTERFACE_H
#define THORSANVIL_NISSE_MCP_RESOURCE_INTERFACE_H

#include "NisseMCPConfig.h"
#include "ActionResource.h"
#include "ActionCompletion.h"
#include "Reactor.h"
#include "PathChecker.h"

#include <ostream>
#include <sstream>
#include <string>
#include <string_view>
#include <type_traits>
#include <map>

namespace ThorsAnvil::Nisse::MCP::ServerType
{
class ResourceActionTransport
{
    ActionTransport<Action::ResourceRead>&  transport;
    Data::OptCRefResultMetaObject           resourceMeta;
    Data::ResultType                        resourceResultType;
    long                                    resourceTtlMs;
    Data::CacheScope                        resourceCacheScope;

    public:
        ResourceActionTransport(Data::OptCRefResultMetaObject& meta, ActionTransport<Action::ResourceRead>& transport)
            : transport{transport}
            , resourceMeta{meta}
            , resourceResultType{Data::ResultType::complete}
            , resourceTtlMs{60'000}
            , resourceCacheScope{Data::CacheScope::Public}
        {}

        void meta(Data::ResultMetaObject& meta)     {resourceMeta = meta;}
        void resultType(Data::ResultType type)      {resourceResultType = type;}
        void ttlMs(long ttl)                        {resourceTtlMs = ttl;}
        void cacheScope(Data::CacheScope scope)     {resourceCacheScope = scope;}

        template<std::ranges::input_range R>
        requires std::convertible_to<std::ranges::range_value_t<R>, Data::TextBlobResourceContentRange>
        void sendResponse(R resourceContent)
        {
            transport.sendResponse(Data::ReadResourceResultOut{resourceMeta, resourceResultType, resourceTtlMs, resourceCacheScope, resourceContent});
        }
};

class Resource: public Data::Resource
{
    PathChecker pathChecker;
    public:
        Resource(std::string_view uriValue)
            : pathChecker{uriValue}
        {
            if (pathChecker.isTemplate()) {
                uriTemplate = uriValue;
            }
            else {
                uri = uriValue;
            }
        }
        virtual ~Resource()  {}
        virtual void getResource(ResourceActionTransport& resourceTransport, MapString const& val) const = 0;
        virtual bool hasCompletion() const {return false;}
        virtual bool complete(Data::ResourceTemplateReference const&, Data::CompleteRequestParams&, ActionTransport<Action::CompletionComplete>&)    {return false;}

        bool isTemplate()                                        const {return pathChecker.isTemplate();}
        bool matchURL(std::string_view uri, MapString& valueMap) const {return pathChecker.match(uri, valueMap);}
};
}
#endif
