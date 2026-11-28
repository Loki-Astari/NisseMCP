#include "MapPODValue.h"
#include "PODValue.h"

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

std::size_t MapPODValueSerializer::getPrintSize(ThorsAnvil::Serialize::PrinterInterface& printer, MapPODValue const& object)
{
    return Traits::getPrintSize(printer, static_cast<MapPODValueStorage const&>(object), false);
}

void MapPODValueSerializer::writeCustom(ThorsAnvil::Serialize::Serializer& parent, ThorsAnvil::Serialize::PrinterInterface& printer, MapPODValue const& object)
{
    ThorsAnvil::Serialize::SerializerForBlock<type, MapPODValueStorage>
        block{parent, printer, static_cast<MapPODValueStorage const&>(object)};
    block.printMembers();
}

void MapPODValueSerializer::readCustom(ThorsAnvil::Serialize::DeSerializer& parent, ThorsAnvil::Serialize::ParserInterface& parser, MapPODValue& object)
{
    ThorsAnvil::Serialize::DeSerializationForBlock<type, MapPODValueStorage>    block{parent, parser};
    block.scanObject(static_cast<MapPODValueStorage&>(object));
}
