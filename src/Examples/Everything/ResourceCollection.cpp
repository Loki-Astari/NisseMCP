#include "ResourceCollection.h"
#include "Utility.h"
#include "ServerIcons.h"

#include <string>
#include <string_view>
#include <format>
#include <ostream>
#include <algorithm>
#include <functional>

// Based on https://github.com/modelcontextprotocol/servers/blob/main/src/everything/resources/collections.ts


using namespace std::string_literals;
using namespace std::string_view_literals;

std::string      const mimeType             = "application/json"s;
std::string_view const summerSpecialsURI    = "demo://resource/collection/summer-specials"sv;
std::string_view const collectionByCategory = "demo://resource/collection/by-category/{category}"sv;
std::string_view const collectionById       = "demo://resource/collection/item/{itemId}"sv;

std::string CollectionItem::collectionItemUri() const
{
    return std::format("{}/{}", collectionById, id);
}

void ResourceCollection::complete(MCP::Data::ResourceTemplateReference const& , MCP::Data::CompleteRequestParams& param, MCP::ServerType::CompletionActionTransport& transport)
{
    transport.sendResponse(options
                        |  std::views::filter([&param](std::string const& v){return v.starts_with(param.argument.value);}));
}

MCP::Data::TextBlobResourceContentRange CollectionItem::outputResource() const
{
    std::string collectionData;
    collectionData << ThorsAnvil::Serialize::jsonExporter(*this);

    return {MCP::Data::ResourceContentType::Text, collectionItemUri(), mimeType, std::move(collectionData)};
};

ResourceCollectionCollectionItem::ResourceCollectionCollectionItem(CollectionItems const& collection)
    : ResourceCollection{summerSpecialsURI, collection, {}}
{
    name = "summer-specials"s;
    title = "Summer Specials Collection"s;
    icons = resourceIcons;
    mimeType = mimeType;
    description = "A resource collection: one read returns every item in the catalog as a separate content, each under its own demo://resource/collection/item/{itemId} URI."s;

}

void ResourceCollectionCollectionItem::getResource(MCP::ServerType::ResourceActionTransport& resourceTransport, MCP::MapString const&, MCP::Data::InputResponses const&) const
{
    std::vector<MCP::Data::TextBlobResourceContentRange>     out;
    for (auto const& item: collection) {
        out.emplace_back(item.outputResource());
    }
    resourceTransport.sendResponse(out);
}

CollectionByCategory::CollectionByCategory(CollectionItems const& collection)
    : ResourceCollection{collectionByCategory, collection, buildOptions(collection)}
{
    title = "Collection by Category"s;
    icons = resourceTemplateIcons;
    mimeType = mimeType;
    description = R"(A resource collection filtered by the {category} variable (${COLLECTION_CATEGORIES.join(", ")}): one read returns each item in that category as a separate content, under its own URI.)"s;
}

std::vector<std::string> CollectionByCategory::buildOptions(CollectionItems const& collection)
{
    auto filter =  collection | std::views::transform(&CollectionItem::category) | std::views::common;
    std::vector<std::string> data{std::begin(filter), std::end(filter)};
    std::sort(std::begin(data), std::end(data));
    auto newEnd = std::unique(std::begin(data), std::end(data));
    data.erase(newEnd, std::end(data));
    return data;
}

void CollectionByCategory::getResource(MCP::ServerType::ResourceActionTransport& resourceTransport, MCP::MapString const& values, MCP::Data::InputResponses const&) const
{
    std::string category = getOrDefault(values, "category"s, ""s);
    resourceTransport.sendResponse(collection
                                 | std::views::filter([&category](CollectionItem const& item){return item.category == category;})
                                 |  std::views::transform(&CollectionItem::outputResource)
                                  );
}

CollectionItemById::CollectionItemById(CollectionItems const& collection)
    : ResourceCollection{collectionById, collection, buildOptions(collection)}
{
    title = "Collection Item";
    icons = resourceTemplateIcons;
    mimeType = mimeType;
    description = "One item of the resource collections, selected by the {itemId} variable (1 to 5). The collections return their items under these URIs.";


}

std::vector<std::string> CollectionItemById::buildOptions(CollectionItems const& collection)
{
    auto filter =  collection | std::views::transform(&CollectionItem::id) | std::views::transform([](int id){return std::to_string(id);}) | std::views::common;
    return {std::begin(filter), std::end(filter)};
}

void CollectionItemById::getResource(MCP::ServerType::ResourceActionTransport& resourceTransport, MCP::MapString const& values, MCP::Data::InputResponses const&) const
{
    std::string itemIdStr = getOrDefault(values, "itemId"s, ""s);
    int         itemId = std::stoi(itemIdStr);
    auto find = std::find_if(std::begin(collection), std::end(collection), [&itemId](CollectionItem const& item){return item.id == itemId;});
    if (find == std::end(collection)) {
        throw MCP::MCPInvalidParam{"No Id found", MCP::ErrorMsg{uri.value()}};
    }
    resourceTransport.sendResponse(find->outputResource());
}
