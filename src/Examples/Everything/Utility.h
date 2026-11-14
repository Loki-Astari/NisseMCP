#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_UTILITY_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_UTILITY_H

#include <map>
#include <string>
#include "ThorsCrypto/base64.h"

template<typename Map, typename Key>
auto getOrDefault(Map const& m, Key const& k, typename Map::mapped_type const& defaultValue) -> typename Map::mapped_type const&
{
    auto find = m.find(k);
    if (find != std::end(m)) {
        return find->second;
    }
    return defaultValue;
}

inline
std::string base64Encode(std::string_view bytes)
{
    return std::string(ThorsAnvil::Crypto::make_encode64(std::begin(bytes)), ThorsAnvil::Crypto::make_encode64(std::end(bytes)));
}


#endif
