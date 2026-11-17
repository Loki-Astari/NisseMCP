#include "ResourceCollection.h"
#include "ServerIcons.h"
#include "NisseMCP/JsonCommon.h"
#include "NisseMCP/ResourceReader.h"

// Based on https://github.com/modelcontextprotocol/servers/blob/main/src/everything/resources/collections.ts


ThorsAnvil_MakeTrait(CollectionItem, id, name, price, category);

const CollectionItems collectionItems
{
    { .id= 1, .name= "Summer Hat",      .price= 29.99, .category= "accessories" },
    { .id= 2, .name= "Beach Towel",     .price= 19.99, .category= "accessories" },
    { .id= 3, .name= "Sunglasses",      .price= 49.99, .category= "accessories" },
    { .id= 4, .name= "Flip Flops",      .price= 14.99, .category= "footwear" },
    { .id= 5, .name= "Sunscreen SPF50", .price= 12.99, .category= "skincare" },
};


std::string const mimeType = "application/json";
std::string const collectionUriBase = "demo://resource/collection";
std::string const itemUriBase = std::format("{}/item", collectionUriBase);
std::string const categoryUriBase = std::format("{}/by-category", collectionUriBase);
std::string const summerSpecialsURI = std::format("{}/summer-specials", collectionUriBase);

inline std::string collectionItemUri(int id) {return std::format("{}/{}", itemUriBase, id);}

auto itemContents = [](MCP::ResourceReader& reader, CollectionItem const& item)
{
    std::ostream& output = reader.getOutput(collectionItemUri(item.id), MCP::Json::Text, mimeType);
    output << ThorsAnvil::Serialize::jsonExporter(item);
};

ResourceCollectionCollectionItem::ResourceCollectionCollectionItem()
    : ResourceCollection{summerSpecialsURI, collectionItems, itemContents}
{
    name = "summer-specials";
    title = "Summer Specials Collection";
    icons = resourceIcons;
    mimeType = mimeType;
    description = "A resource collection: one read returns every item in the catalog as a separate content, each under its own demo://resource/collection/item/{itemId} URI.";
}

// TODO Resource Templace: collection-by-category
// TODO Resource Templace: collection-item
