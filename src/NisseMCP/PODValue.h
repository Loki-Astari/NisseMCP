#ifndef THORSANVIL_NISSE_MCP_POD_VALUE_H
#define THORSANVIL_NISSE_MCP_POD_VALUE_H

#include "NisseMCPConfig.h"
#include "DataCommon.h"

#include "ThorSerialize/Serialize.h"
#include "ThorSerialize/Traits.h"
#include "ThorSerialize/SerUtil.h"
#include "ThorSerialize/CustomSerializer.h"
#include "ThorSerialize/JsonThor.h"
#include "ThorsLogging/ThorsLogging.h"
#include <optional>
#include <utility>
#include <vector>
#include <variant>

namespace ThorsAnvil::Nisse::MCP::Data
{
enum class PODType      {String, Boolean, Integer, Number, Array, Object, Null};
enum class PODSpecial   {Array, Object};
}

ThorsAnvil_MakeEnumAlt(ThorsAnvil::Nisse::MCP::Data::PODType, "string", "boolean", "integer", "number", "array", "object", "null");

namespace ThorsAnvil::Nisse::MCP::Data
{

inline std::string_view to_string_view(PODType type)
{
    return ThorsAnvil::Serialize::Traits<PODType>::getValues()[static_cast<int>(type)];
}

using OptPODType = std::optional<PODType>;
using PODTypes = std::vector<PODType>;
using ListPODType = std::initializer_list<PODType>;

enum StringFormat   {None, Uri};
using OptStringFormat = std::optional<StringFormat>;

class PODValueSerializer;
class PODValue
{
    public:
    using PrintableType = std::variant<std::string, bool, long, double, int*, JSONObject>;
    private:
    PODType            type;
    PrintableType      value;
    friend class PODValueSerializer;

    public:
        PODValue()               : type{PODType::Null}, value{nullptr} {}
        PODValue(PODValue const&)             = default;
        PODValue(PODValue&& c) noexcept
            : type{PODType::Null}
            , value{nullptr}
        {
            swap(c);
        }
        PODValue& operator=(PODValue v) noexcept
        {
            swap(v);
            return *this;
        }
        void swap(PODValue& other) noexcept
        {
            using std::swap;
            swap(type,  other.type);
            swap(value, other.value);
        }
        friend void swap(PODValue& lhs, PODValue& rhs)  {lhs.swap(rhs);}

        PODValue(std::string v)  : type{PODType::String},  value{std::move(v)} {}
        PODValue(char const* v)  : type{PODType::String},  value{std::move(v)} {}
        PODValue(bool v)         : type{PODType::Boolean}, value{v} {}
        PODValue(long v)         : type{PODType::Integer}, value{v} {}
        PODValue(double v)       : type{PODType::Number},  value{v} {}
        PODValue(std::nullptr_t) : type{PODType::Null},    value{nullptr} {}
        PODValue(PODSpecial specialType, JSONObject json)
            : value{std::move(json)}
        {
            switch (specialType)
            {
                case PODSpecial::Array:  type = PODType::Array;  break;
                case PODSpecial::Object: type = PODType::Object; break;
            }
        }

        PODValue& operator=(std::string v)   {type = PODType::String;    value = std::move(v);return *this;}
        PODValue& operator=(char const* v)   {type = PODType::String;    value = std::move(v);return *this;}
        PODValue& operator=(bool v)          {type = PODType::Boolean;   value = v;return *this;}
        PODValue& operator=(long v)          {type = PODType::Integer;   value = v;return *this;}
        PODValue& operator=(double v)        {type = PODType::Number;    value = v;return *this;}
        PODValue& operator=(nullptr_t)       {type = PODType::Null;      value = nullptr;return *this;}

        bool operator==(PODValue const& rhs) const {return type == rhs.type && value == rhs.value;}

        PrintableType&       getValue()         {return value;}
        PrintableType const& getValue() const   {return value;}
        PODType              getType()  const   {return type;}
        template<typename T>
        T const&             getData()  const&  {return std::get<T>(value);}
        template<typename T>
        T&&                  getData() &&       {return std::move(std::get<T>(value));}
    private:
};

template<typename T>
requires std::is_same_v<std::remove_const_t<T>, PODValue>
ThorsAnvil::Serialize::GetPrintableType_t<T>& streamableValue(T& object) {return object.getValue();}

class PODValueSerializer: public ThorsAnvil::Serialize::CustomSerializer
{
    public:
        template<typename T>
        static void readCustom(ThorsAnvil::Serialize::DeSerializer& /*parent*/, ThorsAnvil::Serialize::ParserInterface& parser, T& object)
        {
            auto token = parser.getToken();
            if ((token == ThorsAnvil::Serialize::ParserToken::MapStart) || (token == ThorsAnvil::Serialize::ParserToken::ArrayStart))
            {
                parser.pushBackToken(token);
                object.type = (token == ThorsAnvil::Serialize::ParserToken::MapStart) ? PODType::Object : PODType::Array;

                JSONObject  data;
                ThorsAnvil::Serialize::DeSerializer                             deSerializer{parser, false};
                ThorsAnvil::Serialize::DeSerializationForBlock<ThorsAnvil::Serialize::TraitType::AnyBlock, JSONObject>      block{deSerializer, parser};
                block.scanObject(data);
                object.value= std::move(data);
            }
            else if (token == ThorsAnvil::Serialize::ParserToken::Value)
            {

                switch (parser.peekType())
                {
                    case ThorsAnvil::Serialize::ValueType::Bool:    {bool value;        parser.getValue(value);object.type = PODType::Boolean;   object.value = value;break;}
                    case ThorsAnvil::Serialize::ValueType::String:  {std::string value; parser.getValue(value);object.type = PODType::String;    object.value = value;break;}
                    case ThorsAnvil::Serialize::ValueType::Null:    {                 parser.ignoreDataValue();object.type = PODType::Null;      object.value = 0L;   break;}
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
};
using OptPODValue = std::optional<PODValue>;
using PODValueMap = std::map<std::string, PODValue>;
using OptPODValueMap = std::optional<PODValueMap>;

}

ThorsAnvil_MakeTraitCustomSerialize(ThorsAnvil::Nisse::MCP::Data::PODValue, ThorsAnvil::Nisse::MCP::Data::PODValueSerializer);

#endif
