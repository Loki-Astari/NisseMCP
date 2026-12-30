#include <gtest/gtest.h>
#include "MapPODValue.h"
#include "PODValue.h"
#include "ThorSerialize/JsonThor.h"

using namespace ThorsAnvil::Nisse::MCP;

TEST(MapPODValueTest, CheckConstAccessToData)
{
    Data::MapPODValue           data;
    Data::MapPODValue const&    constData = data;

    data.insert_or_assign("Plop", Data::PODValue{true});

    EXPECT_EQ(Data::PODValue{true}, constData["Plop"]);
}

TEST(MapPODValueTest, CheckConstAccessToNoData)
{
    Data::MapPODValue           data;
    Data::MapPODValue const&    constData = data;

    data.insert_or_assign("Plop", Data::PODValue{true});

    EXPECT_EQ(Data::PODType::Null, constData["Ploper"].getType());
}

extern ThorsAnvil::Serialize::PrinterConfig  streamConfig;
TEST(MapPODValueTest, Serialize)
{
    Data::MapPODValue           data;
    data.insert_or_assign("Plop", Data::PODValue{true});

    std::string out;
    out << ThorsAnvil::Serialize::jsonExporter(data, streamConfig);

    EXPECT_EQ(R"({"Plop":true})", out);
}
#if 0
PODValue const& MapPODValue::operator[](std::string const& index) const
{
    static PODValue const  missedIndex;

    auto f = find(index);
    if (f == end()) {
        return missedIndex;
    }
    return f->second;
}
namespace ThorsAnvil::Nisse::MCP::Data
{

class MapPODValue;
using MapPODValueStorage = std::map<std::string, PODValue>;
using MapPODValueSerializer = ThorsAnvil::Serialize::SerializeSimpleCast<MapPODValue, MapPODValueStorage>;
class MapPODValue: private MapPODValueStorage
{
    friend MapPODValueSerializer;
    public:
        using MapPODValueStorage::MapPODValueStorage;
        using MapPODValueStorage::insert_or_assign;
        using MapPODValueStorage::find;
        using MapPODValueStorage::begin;
        using MapPODValueStorage::end;
        PODValue const& operator[](std::string const& index) const;
};

}

#endif
