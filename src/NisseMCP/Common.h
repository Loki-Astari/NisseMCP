#ifndef THORSANVIL_NISSE_MCP_COMMON_H
#define THORSANVIL_NISSE_MCP_COMMON_H

#include "NisseMCPConfig.h"
#include <optional>
#include <vector>
#include <string>

namespace ThorsAnvil::Nisse::MCP
{
    enum class Version {v2024_11_05, v2025_03_26, v2025_06_18, v2025_11_25, v2026_07_28};

    enum class Type {Invalid, Local, Server};

    using OptString     = std::optional<std::string>;
    using Strings       = std::vector<std::string>;
    using OptStrings    = std::optional<Strings>;

}

#endif
