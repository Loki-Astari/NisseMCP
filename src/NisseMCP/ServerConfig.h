#ifndef THORSANVIL_NISSE_MCP_SERVER_CONFIG_H
#define THORSANVIL_NISSE_MCP_SERVER_CONFIG_H

#include "NisseMCPConfig.h"
#include "Common.h"
#include "ActionPrompt.h"
#include "ActionDiscovery.h"
#include "ActionResource.h"
#include "ActionTool.h"
#include "ActionCompletion.h"
#include "ServerTransport.h"
#include "PathChecker.h"

#include "ThorSerialize/JsonThor.h"

#include <string>
#include <string_view>
#include <vector>
#include <optional>
#include <functional>
#include <chrono>
#include <algorithm>

namespace ThorsAnvil::Nisse::MCP
{

class ServerConfigBuilder;
class Server;
class ServerConfig
{
    friend class ServerConfigBuilder;
    friend class Server;

    std::string             name;
    std::string             version;
    std::string             instructions;
    std::vector<Version>    supported;
    long                    ttlMs;
    bool                    promptUpdateNotify;
    bool                    resourceUpdateNotify;
    bool                    toolUpdateNotify;

    public:
        ServerConfig(std::string_view name, std::string_view version)
            : name{name}
            , version{version}
            , instructions{}
            , ttlMs{360000}
            , promptUpdateNotify{true}
            , resourceUpdateNotify{true}
            , toolUpdateNotify{true}
        {}
};

class ServerConfigBuilder
{
    ServerConfig    output;
    public:
        ServerConfigBuilder(std::string_view name, std::string_view version)
            : output{name, version}
        {}

        ServerConfigBuilder&& instructions(std::string_view instructions)       && {output.instructions = instructions;return std::move(*this);}
        ServerConfigBuilder&& addSupportedVersion(Version v)                    && {output.supported.emplace_back(v);return std::move(*this);}
        template<typename Rep, typename Period>
        ServerConfigBuilder&& setTTL(std::chrono::duration<Rep, Period> time)   && {output.ttlMs = std::chrono::duration_cast<std::chrono::milliseconds>(time).count(); return std::move(*this);}
        ServerConfigBuilder&& disablePromptUpdateNotify()                       && {output.promptUpdateNotify=false;return std::move(*this);}
        ServerConfigBuilder&& disableToolUpdateNotify()                         && {output.toolUpdateNotify=false;return std::move(*this);}
        ServerConfigBuilder&& disableResourceUpdateNotify()                     && {output.resourceUpdateNotify=false;return std::move(*this);}

        ServerConfig&& build()                                                  && {return std::move(output);}
};

}

#endif
