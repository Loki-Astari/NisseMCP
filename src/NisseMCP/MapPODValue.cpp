#include "MapPODValue.h"

using namespace ThorsAnvil::Nisse::MCP::Data;

PODValue const  MapPODValue::missedIndex;

PODValue const& MapPODValue::operator[](std::string const& index) const
{
    auto f = find(index);
    if (f == end()) {
        return missedIndex;
    }
    return f->second;
}
