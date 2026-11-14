#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_UTILITY_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_UTILITY_H

template<typename Map, typename Key>
auto getOrDefault(Map const& m, Key const& k, typename Map::mapped_type const& defaultValue) -> typename Map::mapped_type const&
{
    auto find = m.find(k);
    if (find != std::end(m)) {
        return find->second;
    }
    return defaultValue;
}


#endif
