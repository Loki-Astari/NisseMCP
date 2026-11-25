#include "PODValue.h"

using namespace ThorsAnvil::Nisse::MCP::Data;

PODValue const  MapPODValue::missedIndex;


PODValue::PODValue()
    : type{PODType::Null}
    , value{nullptr}
{}

PODValue::PODValue(PODValue&& c) noexcept
    : type{PODType::Null}
    , value{nullptr}
{
    swap(c);
}

PODValue& PODValue::operator=(PODValue v) noexcept
{
    swap(v);
    return *this;
}

void PODValue::swap(PODValue& other) noexcept
{
    using std::swap;
    swap(type,  other.type);
    swap(value, other.value);
}

PODValue PODValue::scanJSON(std::string_view json)
{
    PODValue result;
    json >> ThorsAnvil::Serialize::jsonImporter(result);
    return result;
}

void PODValueSerializer::readCustom(ThorsAnvil::Serialize::DeSerializer& parent, ThorsAnvil::Serialize::ParserInterface& parser, PODValue& object)
{
    auto token = parser.getToken();
    if ((token == ThorsAnvil::Serialize::ParserToken::MapStart) || (token == ThorsAnvil::Serialize::ParserToken::ArrayStart))
    {
        parser.pushBackToken(token);
        object.type = (token == ThorsAnvil::Serialize::ParserToken::MapStart) ? PODType::Object : PODType::Array;

        JSONObject  data;
        ThorsAnvil::Serialize::DeSerializationForBlock<ThorsAnvil::Serialize::TraitType::AnyBlock, JSONObject>      block{parent, parser};
        block.scanObject(data);
        object.value= std::move(data);
    }
    else if (token == ThorsAnvil::Serialize::ParserToken::Value)
    {

        switch (parser.peekType())
        {
            case ThorsAnvil::Serialize::ValueType::Bool:    {bool value;        parser.getValue(value);object.type = PODType::Boolean;   object.value = value;  break;}
            case ThorsAnvil::Serialize::ValueType::String:  {std::string value; parser.getValue(value);object.type = PODType::String;    object.value = value;  break;}
            case ThorsAnvil::Serialize::ValueType::Null:    {                 parser.ignoreDataValue();object.type = PODType::Null;      object.value = nullptr;break;}
            case ThorsAnvil::Serialize::ValueType::Number:
            {
                double value;
                parser.getValue(value);
                if (value == static_cast<long>(value)) {
                    object.type = PODType::Integer;
                    object.value = static_cast<long>(value);
                }
                else {
                    object.type = PODType::Number;
                    object.value = value;
                }
                break;
            }
            default:
                ThorsLogAndThrowDebug(std::runtime_error, "ThorsAnvil::Nisse::MCP::IdSerializer", "readCustom", "Expected integer or string for id");
        }
    }
}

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
    ThorsAnvil::Serialize::SerializerForBlock<type, MapPODValueStorage>         block{parent, printer, static_cast<MapPODValueStorage const&>(object)};
    block.printMembers();
}

void MapPODValueSerializer::readCustom(ThorsAnvil::Serialize::DeSerializer& parent, ThorsAnvil::Serialize::ParserInterface& parser, MapPODValue& object)
{
    ThorsAnvil::Serialize::DeSerializationForBlock<type, MapPODValueStorage>    block{parent, parser};
    block.scanObject(static_cast<MapPODValueStorage&>(object));
}
