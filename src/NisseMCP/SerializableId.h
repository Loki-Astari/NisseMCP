#ifndef THORSANVIL_NISSE_MCP_SERIALIZABLE_ID
#define THORSANVIL_NISSE_MCP_SERIALIZABLE_ID

#include "NisseMCPConfig.h"

#include <ThorsLogging/ThorsLogging.h>
#include <ThorSerialize/Traits.h>
#include <ThorSerialize/SerUtil.h>
#include <ThorSerialize/JsonThor.h>

#include <variant>
#include <string>
#include <type_traits>
#include <any>
#include <stdexcept>
#include <optional>

namespace ThorsAnvil::Nisse::MCP
{

// An object that can be a String / Number
using SerializableId                = std::variant<std::string, long>;
using OptSerializableId             = std::optional<SerializableId>;

struct StreamSerializableId
{
    std::ostream& stream;
    StreamSerializableId(std::ostream& stream): stream{stream} {}

    template<typename T>
    void operator()(T const& data)  const {stream << data;}
};

}

inline
std::ostream& operator<<(std::ostream& stream, ThorsAnvil::Nisse::MCP::SerializableId const& value)
{
    std::visit(ThorsAnvil::Nisse::MCP::StreamSerializableId(stream), value);
    return stream;
}

namespace ThorsAnvil::Nisse::MCP
{

class IdSerializer
{
    struct IdWriter
    {
        ThorsAnvil::Serialize::Serializer&          parent;
        ThorsAnvil::Serialize::PrinterInterface&    printer;
        template<typename T>
        void operator()(T const& val) const
        {
            using Base = std::remove_cvref_t<T>;
            using Traits = ThorsAnvil::Serialize::Traits<Base>;
            Base const& val1 =  std::any_cast<Base>(val);
            ThorsAnvil::Serialize::SerializerForBlock<Traits::type, Base> serializer(parent, printer, val1);
            serializer.printMembers();
        }
    };
    struct IdSizer
    {
        ThorsAnvil::Serialize::PrinterInterface&    printer;
        template<typename T>
        std::size_t operator()(T const& val) const
        {
            using Base = std::remove_cvref_t<T>;
            using Traits = ThorsAnvil::Serialize::Traits<Base>;
            return Traits::getPrintSize(printer, val, true);
        }
    };
    public:
        template<typename T>
        static std::size_t getPrintSize(ThorsAnvil::Serialize::PrinterInterface& printer, T const& object)
        {
            return std::visit(IdSizer{printer}, object);
        }
        template<typename T>
        static void writeCustom(ThorsAnvil::Serialize::Serializer& parent, ThorsAnvil::Serialize::PrinterInterface& printer, T const& object)
        {
            std::visit(IdWriter{parent, printer}, object);
        }
        template<typename T>
        static void readCustom(ThorsAnvil::Serialize::DeSerializer& /*parent*/, ThorsAnvil::Serialize::ParserInterface& parser, T& object)
        {
            auto token = parser.getToken();
            if (token != ThorsAnvil::Serialize::ParserToken::Value) {
                ThorsLogAndThrowDebug(std::runtime_error, "ThorsAnvil::Nisse::MCP::IdSerializer", "readCustom", "Expected Value! Got: ", ThorsAnvil::Serialize::jsonExporter(token));
            }
            switch (parser.peekType())
            {
                case ThorsAnvil::Serialize::ValueType::Number:  {long value;        parser.getValue(value);object = value;break;}
                case ThorsAnvil::Serialize::ValueType::String:  {std::string value; parser.getValue(value);object = value;break;}
                default:
                    ThorsLogAndThrowDebug(std::runtime_error, "ThorsAnvil::Nisse::MCP::IdSerializer", "readCustom", "Expected integer or string for id");
            }
        }
};

}

ThorsAnvil_MakeTraitCustomSerialize(ThorsAnvil::Nisse::MCP::SerializableId,                ThorsAnvil::Nisse::MCP::IdSerializer);

#endif
