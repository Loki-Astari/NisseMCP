#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_RESOURCE_COLLECTION_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_RESOURCE_COLLECTION_H

#include "NisseMCP/Server.h"
#include "ThorSerialize/JsonThor.h"
#include "ThorSerialize/Traits.h"
namespace MCP = ThorsAnvil::Nisse::MCP;

struct CollectionItem
{
    int                 id;
    std::string         name;
    float               price;
    std::string         category;

    std::string collectionItemUri() const;
    void outputResource(MCP::ServerResourceTransport& resourceTransport) const;
};

ThorsAnvil_MakeTrait(CollectionItem, id, name, price, category);

using CollectionItems = std::vector<CollectionItem>;

class ResourceCollection: public MCP::ServerType::Resource
{
    protected:
    CollectionItems const&    collection;
    public:
        ResourceCollection(std::string_view uri, CollectionItems const& collection)
            : Resource(uri)
            , collection{collection}
        {}
};

class ResourceCollectionCollectionItem: public ResourceCollection
{
    public:
        ResourceCollectionCollectionItem(CollectionItems const& collection);
        virtual void getResource(MCP::ServerResourceTransport& resourceTransport, MCP::TemplateValueMap const&) const override;
};

class CollectionByCategory: public ResourceCollection
{
    public:
        CollectionByCategory(CollectionItems const& collection);
        virtual void getResource(MCP::ServerResourceTransport& resourceTransport, MCP::TemplateValueMap const&) const override;
};

class CollectionItemById: public ResourceCollection
{
    public:
        CollectionItemById(CollectionItems const& collection);
        virtual void getResource(MCP::ServerResourceTransport& resourceTransport, MCP::TemplateValueMap const&) const override;
};

#endif
