#ifndef THORSANVIL_NISSE_MCP_COMMON_H
#define THORSANVIL_NISSE_MCP_COMMON_H

#include "NisseMCPConfig.h"

namespace ThorsAnvil::Nisse::MCP
{
    enum class Version {v2024_11_05, v2025_03_26, v2025_06_18, v2025_11_25, v2026_07_28};

    enum class Type {Invalid, Local, Server};

}

#endif
