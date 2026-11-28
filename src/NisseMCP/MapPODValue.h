#ifndef THORSANVIL_NISSE_MCP_MAP_POD_VALUE_H
#define THORSANVIL_NISSE_MCP_MAP_POD_VALUE_H

#include "NisseMCPConfig.h"

#include "ThorSerialize/Traits.h"
#include "ThorSerialize/SerUtil.h"

#include <string>
#include <map>
#include <optional>

namespace ThorsAnvil::Nisse::MCP::Data
{

class PODValue;
using MapPODValueStorage = std::map<std::string, PODValue>;
class MapPODValueSerializer;
class MapPODValue: private MapPODValueStorage
{
    friend class MapPODValueSerializer;
    private:
        static PODValue const  missedIndex;
    public:
        using MapPODValueStorage::insert_or_assign;
        using MapPODValueStorage::find;
        using MapPODValueStorage::begin;
        using MapPODValueStorage::end;
        using MapPODValueStorage::operator[];
        PODValue const& operator[](std::string const& index) const;
};

class MapPODValueSerializer
{
    using Traits = ThorsAnvil::Serialize::Traits<MapPODValueStorage>;
    static auto constexpr type = Traits::type;

    public:
        static std::size_t  getPrintSize(ThorsAnvil::Serialize::PrinterInterface& printer, MapPODValue const& object);
        static void         writeCustom(ThorsAnvil::Serialize::Serializer& parent, ThorsAnvil::Serialize::PrinterInterface& printer, MapPODValue const& object);
        static void         readCustom(ThorsAnvil::Serialize::DeSerializer& parent, ThorsAnvil::Serialize::ParserInterface& parser, MapPODValue& object);
};
using OptMapPODValue = std::optional<MapPODValue>;

}

ThorsAnvil_MakeTraitCustomSerialize(ThorsAnvil::Nisse::MCP::Data::MapPODValue, ThorsAnvil::Nisse::MCP::Data::MapPODValueSerializer);

#endif
