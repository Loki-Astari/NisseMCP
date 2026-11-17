#include "ResourceMinted.h"

#include "ServerIcons.h"
#include "Utility.h"

#include "NisseMCP/JsonPrompt.h"
#include "NisseMCP/ResourceReader.h"

#include <chrono>
#include <cstdlib>
#include <numeric>
#include <string>
#include <map>
#include <chrono>
#include <algorithm>

using namespace std::string_literals;

constexpr std::chrono::milliseconds mintedResourceTtlms{10 * 60'000};
constexpr int maxMintedResources = 100;
constexpr int maxMintedBytes = 64 * 1024 * 1024;

const std::string mintedUriTemplate = "demo://resource/minted/{id}/{name}";

using Time = std::chrono::time_point<std::chrono::system_clock>;
struct MintedResource
{
    std::string         name;
    std::string         mimeType;
    std::string         blob;
    Time                expiresAt;
};

std::map<std::string, MintedResource>   minted;

void sweep(Time now)
{
    std::erase_if(minted, [&now](auto const& item) {return item.second.expiresAt < now;});
}
std::size_t sizeOf(std::string_view uri, MintedResource const& resource)
{
  return uri.size() + resource.name.size() + resource.blob.size();
}

void makeRoom(std::size_t bytes)
{
    std::size_t total = std::accumulate(std::begin(minted), std::end(minted), bytes, [](std::size_t accum, auto const& iter){return accum + sizeOf(iter.first, iter.second);});

    for (auto iter = std::begin(minted); iter != std::end(minted); iter = minted.erase(iter)) {
        if (minted.size() < maxMintedResources && total <= maxMintedBytes) {
            break;
        }
        total -= sizeOf(iter->first, iter->second);
    }
}

std::string randomUUID(){return "1";}
std::string encodeURIComponent(std::string_view name) {return std::string{name};}

ThorsAnvil::Nisse::MCP::Json::ResourceLink  mintBlobResource(std::string_view name, std::string_view mimeType, std::string_view blob)
{
  // One resource larger than the whole budget is refused outright, rather
  // than evicting everything else and still exceeding the budget.
    const std::string uri = std::format("demo://resource/minted/{}/{}", randomUUID(), encodeURIComponent(name));
    const std::size_t size = uri.size() + name.size() + blob.size();

    if (size > maxMintedBytes) {
        throw std::runtime_error{std::format("Cannot keep {} for later reading: its {} bytes exceed the {}-byte limit for minted resources", name, size, maxMintedBytes)};
    }
    auto now = std::chrono::system_clock::now();
    sweep(now);
    makeRoom(size);
    minted[uri] = {.name = std::string{name}, .mimeType = std::string{mimeType}, .blob = std::string{blob}, .expiresAt = now + mintedResourceTtlms};
    return {
                .icons = resourceIcons,
                .name = std::string{name},
                .uri = uri,
                .description = std::format("Created by a tool call; readable for {} minutes at this URI", (mintedResourceTtlms / 60'000)),
                .mimeType = std::string{mimeType}
           };
}

ResourceMinted::ResourceMinted()
    : Resource(mintedUriTemplate)
{
    icons = resourceTemplateIcons;
    description = "A resource a tool created for this client, such as gzip-file-as-resource's output. Readable for ten minutes at the URI the tool returned.";
}

void ResourceMinted::getResource(MCP::ResourceReader& reader, MCP::TemplateValueMap const& val)
{
    sweep(std::chrono::system_clock::now());
    const std::string uri = getOrDefault(val, "uri", ""s);
    auto find = minted.find(uri);
    if (find == std::end(minted)) {
        throw std::runtime_error(uri);
    }

    MintedResource const& resource = find->second;
    std::ostream& output = reader.getOutput(uri, MCP::Json::Blob, resource.mimeType);
    output << resource.blob;
}

void clearMintedResources()
{
    minted.clear();
}
