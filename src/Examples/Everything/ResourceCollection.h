#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_RESOURCE_COLLECTION_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_RESOURCE_COLLECTION_H

#include "NisseMCP/Server.h"
#include "ThorSerialize/JsonThor.h"
#include "ThorSerialize/Traits.h"
namespace MCP = ThorsAnvil::Nisse::MCP;

template<typename C>
class ResourceCollection: public MCP::ServerType::Resource
{
    using Action = std::function<void(MCP::ResourceReader&, typename C::value_type const&)>;
    C const&    collection;
    Action      action;
    public:
        template<typename A>
        ResourceCollection(std::string_view uri, C const& collection, A&& action)
            : Resource(uri)
            , collection{collection}
            , action{std::move(action)}
        {}
        virtual void getResource(MCP::ResourceReader& reader, MCP::TemplateValueMap const&) override
        {
            for (auto const& item: collection) {
                action(reader, item);
            }
        }
};

struct CollectionItem
{
    int                 id;
    std::string         name;
    float               price;
    std::string         category;
};

using CollectionItems = std::vector<CollectionItem>;

class ResourceCollectionCollectionItem: public ResourceCollection<CollectionItems>
{
    public:
        ResourceCollectionCollectionItem();
};

#endif
