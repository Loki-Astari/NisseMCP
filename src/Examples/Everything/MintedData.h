#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_MINTED_DATA_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_MINTED_DATA_H

#include "NisseMCP/DataContent.h"

#include <string>
#include <string_view>
#include <map>
#include <list>
#include <chrono>

using Time = std::chrono::time_point<std::chrono::system_clock>;

struct MintedResource
{
    std::string         name;
    std::string         mimeType;
    std::string         blob;
    Time                expiresAt;
};

class MintedData
{
    friend class MintedDataTest;

    static constexpr std::chrono::milliseconds  mintedResourceTtlms{10 * 60'000};
    static constexpr int                        maxMintedResources{100};
    static constexpr int                        maxMintedBytes{64 * 1024 * 1024};

    using Minted = std::map<std::string, MintedResource>;
    using Order  = std::list<Minted::iterator>;

    Minted      minted;
    Order       oldestFirst;

    public:
        MintedResource const& getResource(std::string const& uri);
        void clearMintedResources();
        ThorsAnvil::Nisse::MCP::Data::ResourceLink mintBlobResource(std::string_view name, std::string_view mimeType, std::string_view blob);

    private:
        void sweep(Time now);
        std::size_t sizeOf(std::string_view uri, MintedResource const& resource);
        void makeRoom(std::size_t bytes);

};

#endif
