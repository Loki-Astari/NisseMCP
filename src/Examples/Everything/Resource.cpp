#include "Resource.h"

std::string const uriBase = "demo://resource/dynamic";
std::string const textUriBase = std::format("{}/text", uriBase);
std::string const blobUriBase = std::format("{}/blob", uriBase);


URL textResourceUri(int resourceId) {return URL{std::format("{}/{}", textUriBase, resourceId)};}
URL blobResourceUri(int resourceId) {return URL{std::format("{}/{}", blobUriBase, resourceId)};}

MCP::Data::TextBlobResourceContent textResource(URL uri, int resourceId)
{
    auto timestamp = std::chrono::system_clock::now();
    return {
                MCP::Data::ResourceContentType::Text,
                uri.toString(),
                "text/plain",
                std::format("Resource {}: This is a plaintext resource created at {:%r}", resourceId, timestamp)
           };
}
MCP::Data::TextBlobResourceContent blobResource(URL uri, int resourceId)
{
    auto timestamp = std::chrono::system_clock::now();
    return {
                MCP::Data::ResourceContentType::Blob,
                uri.toString(),
                "application/octet-stream",
                std::format("Resource {}: This is a base64 blob created at {:%r}", resourceId, timestamp)
           };
}
