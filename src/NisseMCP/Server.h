#ifndef THORSANVIL_NISSE_MCP_SERVER_H
#define THORSANVIL_NISSE_MCP_SERVER_H

#include "NisseMCPConfig.h"
#include "Common.h"
#include "Reactor.h"

namespace ThorsAnvil::Nisse::MCP
{

struct ServerArgs
{
    std::string             name;
    std::string             version;
    std::string             instructions;
    std::vector<Version>    supported;
    long                    ttlMs;
    public:
        ServerArgs(std::string_view name, std::string_view version, std::string_view instructions = "")
            : name{name}
            , version{version}
            , instructions{instructions}
            , ttlMs{360000}
        {}
        ServerArgs&& addSupportedVersion(Version v);
        template<typename Rep, typename Period>
        ServerArgs&& setTTL(std::chrono::duration<Rep, Period> time) {ttlMs = std::chrono::duration_cast<std::chrono::milliseconds>(time).count(); return std::move(*this);}
};

class Server: public Reactor
{
    ServerArgs  args;
    public:
        Server(ServerArgs&& args, Transport& transport);

};

}

#endif
