#ifndef THORSANVIL_NISSE_MCP_COMMON_H
#define THORSANVIL_NISSE_MCP_COMMON_H

#include "NisseMCPConfig.h"

#include "ThorSerialize/Traits.h"

#include <string>
#include <string_view>
#include <vector>
#include <map>
#include <initializer_list>
#include <functional>
#include <optional>

#include <stdio.h>

// From stdio.h
extern char** environ;

namespace ThorsAnvil::Nisse::MCP
{
    using namespace std::string_view_literals;

    enum class Version {v2024_11_05, v2025_03_26, v2025_06_18, v2025_11_25, v2026_07_28};
    using Versions = std::vector<Version>;
    using RefVersions = std::reference_wrapper<Versions>;
    using CRefVersions = std::reference_wrapper<Versions const>;

    enum class Type {Invalid, Local, Server};

    using OptString         = std::optional<std::string>;
    using Strings           = std::vector<std::string>;
    using StringViews       = std::vector<std::string_view>;
    using RefStringViews    = std::reference_wrapper<StringViews>;
    using CRefStringViews   = std::reference_wrapper<const StringViews>;
    using StringsIL         = std::initializer_list<std::string>;
    using StringViews       = std::vector<std::string_view>;
    using OptStrings        = std::optional<Strings>;
    using OptStringView     = std::optional<std::string_view>;
    using OptBool           = std::optional<bool>;
    using OptLong           = std::optional<long>;
    using ListString        = std::initializer_list<std::string>;

    using MapTemplateValue  = std::map<std::string, std::string>;
    using OptMapTemplateValue = std::optional<MapTemplateValue>;

    class MapTemplateValueWithEnvironment: public MapTemplateValue
    {
        public:
            MapTemplateValueWithEnvironment()
            {
                // Pull the local environment into the "Values" map.
                for (char** loop = environ; (*loop); ++loop) {
                    std::string_view variableAndValue{*loop};

                    auto find = variableAndValue.find('=');
                    std::string_view variable = variableAndValue.substr(0, find);
                    std::string_view value    = find == std::string_view::npos ? ""sv : variableAndValue.substr(find + 1);

                    insert_or_assign(std::string{variable}, std::string{value});
                    // Note: This will overridden by:
                    //      1: "Session" info.
                    //      2: RFC-6570 variables.
                    //      3: Query Parameters.

                }
                // TODO: Add session info to values.
            }
    };
}

ThorsAnvil_MakeEnumAlt(ThorsAnvil::Nisse::MCP::Version, "2024-11-05", "2025-03-26", "2025-06-18", "2025-11-25", "2026-07-28");

#endif
