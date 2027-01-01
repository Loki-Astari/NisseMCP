#include "ResourceResource.h"
#include "Utility.h"
#include "Resource.h"
#include "ServerIcons.h"

#include <string>
#include <string_view>

ResourceText::ResourceText(std::string_view externalUri)
    : Resource(externalUri)
{
    name = "Dynamic Text Resource Template";
    uri  = externalUri;
    description = "Plaintext dynamic resource fabricated from the {resourceId} variable, which must be an integer.";
    mimeType = "text/plain";
    icons = resourceIcons;
}

void ResourceText::getResource(MCP::ServerType::ResourceActionTransport& resourceTransport, MCP::MapString const& values, MCP::Data::InputResponses const&) const
{
    using namespace std::string_literals;
    int resourceId = std::stoi(getOrDefault(values, "resourceId", "0"s));
    // TODO: Need to fix the URL.
    resourceTransport.sendResponse(textResource(URL{"X"}, resourceId));
}

ResourceBlob::ResourceBlob(std::string_view externalUri)
    : Resource(externalUri)
{
    name = "Dynamic Blob Resource Template";
    uri  = externalUri;
    description = "Binary (base64) dynamic resource fabricated from the {resourceId} variable, which must be an integer.";
    mimeType = "application/octet-stream";
    icons = resourceIcons;
}

void ResourceBlob::getResource(MCP::ServerType::ResourceActionTransport& resourceTransport, MCP::MapString const& values, MCP::Data::InputResponses const&) const
{
    using namespace std::string_literals;
    int resourceId = std::stoi(getOrDefault(values, "resourceId", "0"s));
    // TODO: Need to fix the URL.
    resourceTransport.sendResponse(blobResource(URL{"X"}, resourceId));
}
