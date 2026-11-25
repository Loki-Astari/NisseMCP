#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_UTILITY_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_UTILITY_H

#include "ThorsCrypto/base64.h"

#include <string>
#include <string_view>
#include <map>

template<typename Map, typename Key, typename Default>
Default getOrDefault(Map const& m, Key const& k, Default defaultValue)
{
    auto find = m.find(k);
    if (find != std::end(m)) {
        return find->second;
    }
    return defaultValue;
}

template<typename Map, typename Key, typename Default>
Default const& getOrDefaultByRef(Map const& m, Key const& k, Default const& defaultValue)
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

inline
int randomUUID()
{
    static int nextId = 0;
    return ++nextId;
}

inline
std::string_view encodeURIComponent(std::string_view name)
{
    return name;
}

#endif
