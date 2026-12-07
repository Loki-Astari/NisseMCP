#include "PromptResource.h"
#include "Utility.h"
#include "ServerIcons.h"
#include "NisseMCP/DataCommon.h"

#include <ranges>
#include <string>
#include <string_view>
#include <format>
#include <chrono>
#include <charconv>

using namespace std::string_view_literals;
using namespace std::string_literals;

std::string_view const resourceTypeText = "Text"sv;
std::string_view const resourceTypeBlob = "Blob"sv;
// std::array<std::string_view, 2> const resourceTypes = { resourceTypeText, resourceTypeBlob };

std::string const uriBase = "demo://resource/dynamic";
std::string const textUriBase = std::format("{}/text", uriBase);
std::string const blobUriBase = std::format("{}/blob", uriBase);

struct URL
{
    std::string  url;
    URL(std::string_view url)
        : url{url}
    {}
    std::string const& toString()   {return url;}
};
URL textResourceUri(int resourceId) {return URL{std::format("{}/{}", textUriBase, resourceId)};}
URL blobResourceUri(int resourceId) {return URL{std::format("{}/{}", blobUriBase, resourceId)};}

MCP::Data::TextBlobResourceContent textResource(URL uri, int resourceId)
{
    auto timestamp = std::chrono::system_clock::now();
    return {
                MCP::Data::ResourceContentType::Text,
                uri.toString(),
                "text/plain",
                std::format("Resource {}: This is a plaintext resource created at {:%FT%TZ}", resourceId, timestamp)
           };
}
MCP::Data::TextBlobResourceContent blobResource(URL uri, int resourceId)
{
    auto timestamp = std::chrono::system_clock::now();
    return {
                MCP::Data::ResourceContentType::Blob,
                uri.toString(),
                "application/octet-stream",
                base64Encode(std::format("Resource {}: This is a base64 blob created at {:%FT%TZ}", resourceId, timestamp))
           };
}


// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/prompts/resource.ts
//   TODO: This Prompt is supposed to support completions.
//         This is not implemented yet so need to comeback to finish that bit off.
PromptResource::PromptResource()
{
    name = "resource-prompt";
    title = "Resource Prompt";
    description = "A prompt that includes an embedded resource reference";
    icons = promptIcons;

    arguments = {
                    {.name = "resourceType", .description = R"(Type of resource to fetch. Must be "Text" or "Blob".)", .required = true},
                    {.name = "resourceId",   .description = R"(ID of the resource to fetch. Must be a positive integer (1 or greater)", .required = true}
                };
}

void PromptResource::execute(MCP::ServerType::PromptActionTransport& transport, MCP::Data::ArgumentValues const& arguments) const
{
    std::string_view resourceType = getOrDefault(arguments, "resourceType", ""sv);
    if (resourceType != resourceTypeText && resourceType != resourceTypeBlob) {
        throw MCP::MCPInvalidParam{MCP::ErrorMsg{std::format("Invalid resourceType: {}. Must be {} or {}.", resourceType, resourceTypeText, resourceTypeBlob)}};
    }
    std::string_view resourceIdStr = getOrDefault(arguments, "resourceId", ""sv);
    int resourceId = 0;
    auto [ptr, ec] = std::from_chars(resourceIdStr.data(), resourceIdStr.data() + resourceIdStr.size(), resourceId);
    if (ec != std::errc{} || ptr != resourceIdStr.data() + resourceIdStr.size()) {
        throw MCP::MCPInvalidParam{MCP::ErrorMsg{std::format("Invalid resourceId: {}. Must be a finite positive integer.", resourceIdStr)}};
    }
    MCP::Data::TextBlobResourceContent resource = resourceType == resourceTypeText ? textResource(textResourceUri(resourceId), resourceId) : blobResource(blobResourceUri(resourceId), resourceId);
    transport.sendResponse(std::initializer_list<MCP::Data::PromptMessage>
           {
                {MCP::Data::Role::user, MCP::Data::TextContent{.text = std::format("This prompt includes the {} resource with id: {}. Please analyze the following resource:", resourceType, resourceId)}},
                {MCP::Data::Role::user, MCP::Data::EmbeddedResource{.resource = std::move(resource)}}
           });
}

void PromptResource::complete(MCP::Data::PromptReference const& /*ref*/, MCP::Data::CompleteRequestParams& param, MCP::ServerType::CompletionActionTransport& transport)
{
    using namespace std::string_view_literals;
    static std::vector<std::string_view>    resourceTypes = {"Text"sv, "Blob"sv};

    if (param.argument.name == "resourceType") {
        transport.sendResponse(resourceTypes | std::views::filter([&param](std::string_view v){return v.starts_with(param.argument.value);}));
    }
    else {
        transport.sendResponse(param.argument.value);
    }
}
