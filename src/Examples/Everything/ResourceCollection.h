#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_RESOURCE_COLLECTION_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_RESOURCE_COLLECTION_H

#include "NisseMCP/ServerTypeResource.h"
#include "ThorSerialize/Traits.h"

#include <vector>

namespace MCP = ThorsAnvil::Nisse::MCP;

struct CollectionItem
{
    int                 id;
    std::string         name;
    float               price;
    std::string         category;

    std::string collectionItemUri() const;
    MCP::Data::TextBlobResourceContentRange outputResource() const;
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
        virtual void getResource(MCP::ServerType::ResourceActionTransport& resourceTransport, MCP::MapString const&) const override;
};

class CollectionByCategory: public ResourceCollection
{
    std::vector<std::string>  options;
    static std::vector<std::string> buildOptions(CollectionItems const& collection);
    public:
        CollectionByCategory(CollectionItems const& collection);
        virtual void getResource(MCP::ServerType::ResourceActionTransport& resourceTransport, MCP::MapString const&) const override;
        virtual bool hasCompletion() const override {return true;}
        virtual void complete(MCP::Data::ResourceTemplateReference const&, MCP::Data::CompleteRequestParams&, MCP::ServerType::CompletionActionTransport&) override;
};

class CollectionItemById: public ResourceCollection
{
    public:
        CollectionItemById(CollectionItems const& collection);
        virtual void getResource(MCP::ServerType::ResourceActionTransport& resourceTransport, MCP::MapString const&) const override;
};

#endif
