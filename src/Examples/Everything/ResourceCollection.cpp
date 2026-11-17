#include "ResourceCollection.h"
#include "NisseMCP/JsonRPC.h"
#include "Utility.h"
#include "NisseMCP/Server.h"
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
    : ResourceCollection{summerSpecialsURI, collectionItems}
{
    name = "summer-specials";
    title = "Summer Specials Collection";
    icons = resourceIcons;
    mimeType = mimeType;
    description = "A resource collection: one read returns every item in the catalog as a separate content, each under its own demo://resource/collection/item/{itemId} URI.";
}

void ResourceCollectionCollectionItem::getResource(MCP::ResourceReader& reader, MCP::TemplateValueMap const&)
{
    for (auto const& item: collection) {
        itemContents(reader, item);
    }
}

CollectionByCategory::CollectionByCategory()
    : ResourceCollection{std::format("{}/{}", categoryUriBase, "{category}"), collectionItems}
{
    title = "Collection by Category";
    icons = resourceTemplateIcons;
    mimeType = mimeType;
    description = R"(A resource collection filtered by the {category} variable (${COLLECTION_CATEGORIES.join(", ")}): one read returns each item in that category as a separate content, under its own URI.)";
}

using namespace std::string_literals;
void CollectionByCategory::getResource(MCP::ResourceReader& reader, MCP::TemplateValueMap const& values)
{
    std::string category = getOrDefault(values, "category", ""s);
    bool found = false;
    for (auto const& item: collection) {
        if (item.category == category) {
            found = true;
            itemContents(reader, item);
        }
    }
    if (!found) {
        throw MCP::MCPInvalidParam{"No category found", MCP::ErrorMsg{uri.value()}};
    }
}

CollectionItemById::CollectionItemById()
    : ResourceCollection{std::format("{}/{}", itemUriBase, "{itemId}"), collectionItems}
{
    title = "Collection Item";
    icons = resourceTemplateIcons;
    mimeType = mimeType;
    description = "One item of the resource collections, selected by the {itemId} variable (1 to 5). The collections return their items under these URIs.";
}

void CollectionItemById::getResource(MCP::ResourceReader& reader, MCP::TemplateValueMap const& values)
{
    std::string itemIdStr = getOrDefault(values, "itemId", ""s);
    int         itemId = std::stoi(itemIdStr);
    auto find = std::find_if(std::begin(collection), std::end(collection), [&itemId](CollectionItem const& item){return item.id == itemId;});
    if (find == std::end(collection)) {
        throw MCP::MCPInvalidParam{"No Id found", MCP::ErrorMsg{uri.value()}};
    }
    itemContents(reader, *find);
}
