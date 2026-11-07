#ifndef THORSANVIL_NISSE_MCP_COMMON_H
#define THORSANVIL_NISSE_MCP_COMMON_H

#include "NisseMCPConfig.h"
#include "ThorSerialize/Traits.h"
#include <optional>
#include <vector>
#include <string>

namespace ThorsAnvil::Nisse::MCP
{
    enum class Version {v2024_11_05, v2025_03_26, v2025_06_18, v2025_11_25, v2026_07_28};
    using Versions = std::vector<Version>;
    using RefVersions = std::reference_wrapper<Versions>;
    using CRefVersions = std::reference_wrapper<Versions const>;

    // https://modelcontextprotocol.io/specification/2026-07-28/schema#logginglevel
    enum class LoggingLevel { debug, info, notice, warning, error, critical, alert, emergency };
    using OptLoggingLevel = std::optional<LoggingLevel>;

    enum class Type {Invalid, Local, Server};

    enum class Theme {light, dark};

    using OptString     = std::optional<std::string>;
    using Strings       = std::vector<std::string>;
    using OptStrings    = std::optional<Strings>;
    using OptStringView = std::optional<std::string_view>;
    using OptBool       = std::optional<bool>;
    using OptLong       = std::optional<long>;

}

ThorsAnvil_MakeEnumAlt(ThorsAnvil::Nisse::MCP::Version, "2024-11-05", "2025-03-26", "2025-06-18", "2025-11-25", "2026-07-28");

#endif
