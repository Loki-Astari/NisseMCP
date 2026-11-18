#include "ResourceCollection.h"
#include "NisseMCP/JsonRPC.h"
#include "Utility.h"
#include "NisseMCP/Server.h"
#include "ServerIcons.h"
#include "NisseMCP/JsonCommon.h"
#include "NisseMCP/ResourceReader.h"

// Based on https://github.com/modelcontextprotocol/servers/blob/main/src/everything/resources/collections.ts


using namespace std::string_literals;
using namespace std::string_view_literals;

std::string_view const mimeType             = "application/json"sv;
std::string_view const summerSpecialsURI    = "demo://resource/collection/summer-specials"sv;
std::string_view const categoryUriBase      = "demo://resource/collection/by-category/{category}"sv;
std::string_view const itemUriBase          = "demo://resource/collection/item/{itemId}"sv;

std::string CollectionItem::collectionItemUri() const
{
    return std::format("{}/{}", itemUriBase, id);
}

void CollectionItem::outputResource(MCP::ServerResourceTransport& resourceTransport) const
{
    std::ostream& output = resourceTransport.getOutput(collectionItemUri(), MCP::Json::Text, mimeType);
    output << ThorsAnvil::Serialize::jsonExporter(*this);
};

ResourceCollectionCollectionItem::ResourceCollectionCollectionItem(CollectionItems const& collection)
    : ResourceCollection{summerSpecialsURI, collection}
{
    name = "summer-specials"s;
    title = "Summer Specials Collection"s;
    icons = resourceIcons;
    mimeType = mimeType;
    description = "A resource collection: one read returns every item in the catalog as a separate content, each under its own demo://resource/collection/item/{itemId} URI."s;
}

void ResourceCollectionCollectionItem::getResource(MCP::ServerResourceTransport& resourceTransport, MCP::TemplateValueMap const&) const
{
    for (auto const& item: collection) {
        item.outputResource(resourceTransport);
    }
}

CollectionByCategory::CollectionByCategory(CollectionItems const& collection)
    : ResourceCollection{categoryUriBase, collection}
{
    title = "Collection by Category"s;
    icons = resourceTemplateIcons;
    mimeType = mimeType;
    description = R"(A resource collection filtered by the {category} variable (${COLLECTION_CATEGORIES.join(", ")}): one read returns each item in that category as a separate content, under its own URI.)"s;
}

using namespace std::string_literals;
void CollectionByCategory::getResource(MCP::ServerResourceTransport& resourceTransport, MCP::TemplateValueMap const& values) const
{
    std::string category = getOrDefault(values, "category"s, ""s);
    bool found = false;
    for (auto const& item: collection) {
        if (item.category == category) {
            found = true;
            item.outputResource(resourceTransport);
        }
    }
    if (!found) {
        throw MCP::MCPInvalidParam{"No category found", MCP::ErrorMsg{uri.value()}};
    }
}

CollectionItemById::CollectionItemById(CollectionItems const& collection)
    : ResourceCollection{itemUriBase, collection}
{
    title = "Collection Item";
    icons = resourceTemplateIcons;
    mimeType = mimeType;
    description = "One item of the resource collections, selected by the {itemId} variable (1 to 5). The collections return their items under these URIs.";
}

void CollectionItemById::getResource(MCP::ServerResourceTransport& resourceTransport, MCP::TemplateValueMap const& values) const
{
    std::string itemIdStr = getOrDefault(values, "itemId"s, ""s);
    int         itemId = std::stoi(itemIdStr);
    auto find = std::find_if(std::begin(collection), std::end(collection), [&itemId](CollectionItem const& item){return item.id == itemId;});
    if (find == std::end(collection)) {
        throw MCP::MCPInvalidParam{"No Id found", MCP::ErrorMsg{uri.value()}};
    }
    find->outputResource(resourceTransport);
}
