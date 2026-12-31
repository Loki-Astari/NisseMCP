#include "ResourceMinted.h"

#include "ServerIcons.h"
#include "Utility.h"

using namespace std::string_literals;

constexpr char    mintedUriFormatter[]  = "demo://resource/minted/{}/{}";

void MintedData::sweep(Time now)
{
    std::erase_if(oldestFirst, [&](auto const& item)
    {
        bool remove = item->second.expiresAt < now;
        if (remove) {
            minted.erase(item);
        }
        return remove;
    });
}

std::size_t MintedData::sizeOf(std::string_view uri, MintedResource const& resource)
{
  return uri.size() + resource.name.size() + resource.blob.size();
}

void MintedData::clearMintedResources()
{
    minted.clear();
    oldestFirst.clear();
}

void MintedData::makeRoom(std::size_t bytes)
{
    std::size_t total = std::accumulate(std::begin(minted), std::end(minted), bytes, [&](std::size_t accum, auto const& iter){return accum + sizeOf(iter.first, iter.second);});

    for (auto iter = std::begin(oldestFirst); iter != std::end(oldestFirst); ++iter) {
        if (minted.size() < maxMintedResources && total <= maxMintedBytes) {
            oldestFirst.erase(std::begin(oldestFirst), iter);
            break;
        }
        total -= sizeOf((*iter)->first, (*iter)->second);
        minted.erase(*iter);
    }
    if (minted.empty()) {
        oldestFirst.clear();
    }
}

ThorsAnvil::Nisse::MCP::Data::ResourceLink MintedData::mintBlobResource(std::string_view name, std::string_view mimeType, std::string_view blob)
{
  // One resource larger than the whole budget is refused outright, rather
  // than evicting everything else and still exceeding the budget.
    const std::string uri = std::format(mintedUriFormatter, randomUUID(), encodeURIComponent(name));
    const std::size_t size = uri.size() + name.size() + blob.size();

    if (size > maxMintedBytes) {
        throw std::runtime_error{std::format("Cannot keep {} for later reading: its {} bytes exceed the {}-byte limit for minted resources", name, size, maxMintedBytes)};
    }
    auto now = std::chrono::system_clock::now();
    sweep(now);
    makeRoom(size);
    auto insert = minted.insert_or_assign(uri, MintedResource{.name = std::string{name}, .mimeType = std::string{mimeType}, .blob = std::string{blob}, .expiresAt = now + mintedResourceTtlms});
    if (insert.second) {
        oldestFirst.emplace_back(insert.first);
    }
    return {
                .icons = resourceIcons,
                .name = std::string{name},
                .uri = uri,
                .description = std::format("Created by a tool call; readable for {} minutes at this URI", (mintedResourceTtlms / 60'000)),
                .mimeType = std::string{mimeType}
           };
}

MintedResource const& MintedData::getResource(std::string const& uri)
{
    sweep(std::chrono::system_clock::now());
    auto find = minted.find(uri);
    if (find == std::end(minted)) {
        throw std::runtime_error(uri);
    }

    MintedResource const& resource = find->second;
    return resource;
}
