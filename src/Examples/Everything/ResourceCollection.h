#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_RESOURCE_COLLECTION_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_RESOURCE_COLLECTION_H

#include "NisseMCP/Server.h"
#include "ThorSerialize/JsonThor.h"
#include "ThorSerialize/Traits.h"
namespace MCP = ThorsAnvil::Nisse::MCP;

template<typename C>
class ResourceCollection: public MCP::ServerType::Resource
{
    protected:
    C const&    collection;
    public:
        ResourceCollection(std::string_view uri, C const& collection)
            : Resource(uri)
            , collection{collection}
        {}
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
        virtual void getResource(MCP::ResourceReader& reader, MCP::TemplateValueMap const&) override;
};

class CollectionByCategory: public ResourceCollection<CollectionItems>
{
    public:
        CollectionByCategory();
        virtual void getResource(MCP::ResourceReader& reader, MCP::TemplateValueMap const&) override;
};

class CollectionItemById: public ResourceCollection<CollectionItems>
{
    public:
        CollectionItemById();
        virtual void getResource(MCP::ResourceReader& reader, MCP::TemplateValueMap const&) override;
};

#endif
