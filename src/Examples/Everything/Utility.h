#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_UTILITY_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_UTILITY_H

#include "NisseMCP/ServerTypeTool.h"
#include "ThorsCrypto/base64.h"

#include <format>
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

// The value of a string field in a form the user filled in. Empty if it is missing or is not a string.
inline
std::string getFormString(ThorsAnvil::Nisse::MCP::Data::ElicitResult const& form, std::string const& field)
{
    namespace Data = ThorsAnvil::Nisse::MCP::Data;

    Data::MapPODValue const     content = form.content.value_or(Data::MapPODValue{});
    Data::PODValue const&       value   = content[field];
    return value.getType() == Data::PODType::String ? value.getData<std::string>() : std::string{};
}

// Used by tools that need something NisseMCP can't do yet (See Missing.md).
// Tell the client nothing happened rather than pretend that it worked.
inline
void sendNotSupported(ThorsAnvil::Nisse::MCP::ServerType::ServerToolTransport& toolTransport, std::string_view action, std::string_view feature)
{
    toolTransport.isError(true);
    toolTransport.sendResponse(ThorsAnvil::Nisse::MCP::Data::TextContent{.text = std::format("Not sent: {}. This server does not support this yet: {}.", action, feature)});
}

#endif
