#ifndef THORSANVIL_NISSE_MCP_RANGE_LINK_H
#define THORSANVIL_NISSE_MCP_RANGE_LINK_H

#include "NisseMCPConfig.h"

#include "ThorSerialize/Traits.h"
#include "ThorSerialize/SerUtil.h"

#include <string>
#include <string_view>
#include <stdexcept>
#include <functional>
#include <ranges>
#include <type_traits>

namespace ThorsAnvil::Nisse::MCP::Data
{

/*
 * Allows you to store a std::range like object in another object without
 * having to know the exact range type at compile time.
 *
 * Useful for building libraries where the range type may be defined in the app.
 * And you don't need to templatise the containing class for any range.
 *
 * The range object is copied into the lambda (WriteFunc/SizeFunc) where
 * it is then used with by the Serialization library.
 */
struct RangeLink
{
    using WriteFunc = std::function<void(ThorsAnvil::Serialize::Serializer& /*parent*/, ThorsAnvil::Serialize::PrinterInterface& /*printer*/)>;
    using SizeFunc  = std::function<std::size_t(ThorsAnvil::Serialize::PrinterInterface& /*printer*/)>;

    WriteFunc       writeFunc;
    SizeFunc        sizeFunc;
    template<std::ranges::range Range>
    RangeLink(Range range)
        : writeFunc{[&, range = range](ThorsAnvil::Serialize::Serializer& parent, ThorsAnvil::Serialize::PrinterInterface& printer)
                        {
                            using DataType = std::decay_t<std::ranges::range_value_t<Range>>;
                            static_assert(
                                std::is_same_v<DataType, std::string> ||
                                std::is_same_v<DataType, std::string_view> ||
                                std::is_same_v<DataType, const char*> ||
                                std::is_same_v<DataType, char*>,
                                "Range must contain elements that are string like"
                            );
                            using Traits = ThorsAnvil::Serialize::Traits<Range>;
                            static auto constexpr type = Traits::type;
                            ThorsAnvil::Serialize::SerializerForBlock<type, Range>         block{parent, printer, range};
                            block.printMembers();
                        }
                   }
        , sizeFunc{[&, range = std::move(range)](ThorsAnvil::Serialize::PrinterInterface& printer)
                        {
                            using Traits = ThorsAnvil::Serialize::Traits<Range>;
                            return Traits::getPrintSize(printer, range, false);
                        }
                  }
    {}
};

struct RangeLinkSerializer
{
    public:
        static std::size_t getPrintSize(ThorsAnvil::Serialize::PrinterInterface& printer, RangeLink const& object)
        {
            return object.sizeFunc(printer);
        }
        static void writeCustom(ThorsAnvil::Serialize::Serializer& parent, ThorsAnvil::Serialize::PrinterInterface& printer, RangeLink const& object)
        {
            object.writeFunc(parent, printer);
        }
        static void readCustom(ThorsAnvil::Serialize::DeSerializer& /*parent*/, ThorsAnvil::Serialize::ParserInterface& /*parser*/, RangeLink& /*object*/)
        {
            throw std::runtime_error("This class not designed for reading. It is output only.");
            // Note: It could potentially be used for reading.
            //       But I don't have a real use case at this point so want to disable this functionality until
            //       I can understand how it could be used.
        }
};

}

ThorsAnvil_MakeTraitCustomSerialize(ThorsAnvil::Nisse::MCP::Data::RangeLink, ThorsAnvil::Nisse::MCP::Data::RangeLinkSerializer);

#endif
