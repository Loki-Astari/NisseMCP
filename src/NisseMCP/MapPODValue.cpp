#include "MapPODValue.h"

using namespace ThorsAnvil::Nisse::MCP::Data;

PODValue const  MapPODValue::missedIndex;

NISSEMCP_HEADER_ONLY_INCLUDE
PODValue const& MapPODValue::operator[](std::string const& index) const
{
    auto f = find(index);
    if (f == end()) {
        return missedIndex;
    }
    return f->second;
}
