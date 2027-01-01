#include "ResourceMinted.h"

#include "ServerIcons.h"
#include "Utility.h"

using namespace std::string_literals;
const std::string mintedUriTemplate = "demo://resource/minted/{id}/{name}"s;

ResourceMinted::ResourceMinted(MintedData& mintedData)
    : Resource(mintedUriTemplate)
    , mintedData{mintedData}
{
    name = "Minted";
    icons = resourceTemplateIcons;
    description = "A resource a tool created for this client, such as gzip-file-as-resource's output. Readable for ten minutes at the URI the tool returned.";
}

void ResourceMinted::getResource(MCP::ServerType::ResourceActionTransport& resourceTransport, MCP::MapString const& val, MCP::Data::InputResponses const&) const
{
    const std::string uri = getOrDefault(val, "uri", ""s);
    MintedResource const& resource = mintedData.getResource(uri);
    resourceTransport.sendResponse(MCP::Data::TextBlobResourceContent{MCP::Data::ResourceContentType::Blob, uri, mimeType, std::string{resource.blob}});
}
