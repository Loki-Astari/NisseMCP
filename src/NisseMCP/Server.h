#ifndef THORSANVIL_NISSE_MCP_SERVER_H
#define THORSANVIL_NISSE_MCP_SERVER_H

#include <string>
#include "NisseMCPConfig.h"
#include "Common.h"
#include "Reactor.h"
#include "JsonDiscovery.h"
#include "JsonPrompt.h"
#include "JsonResource.h"

namespace ThorsAnvil::Nisse::MCP
{

struct ServerArgs
{
    std::string             name;
    std::string             version;
    std::string             instructions;
    std::vector<Version>    supported;
    long                    ttlMs;
    bool                    promptUpdateNotify;

    public:
        ServerArgs(std::string_view name, std::string_view version, std::string_view instructions = "")
            : name{name}
            , version{version}
            , instructions{instructions}
            , ttlMs{360000}
            , promptUpdateNotify{true}
        {}
        ServerArgs&& addSupportedVersion(Version v)                     {supported.emplace_back(v);return std::move(*this);}
        template<typename Rep, typename Period>
        ServerArgs&& setTTL(std::chrono::duration<Rep, Period> time)    {ttlMs = std::chrono::duration_cast<std::chrono::milliseconds>(time).count(); return std::move(*this);}
        ServerArgs&& disablePromptUpdateNotify()                        {promptUpdateNotify=false;return std::move(*this);}
};

class Prompt: public Json::Prompt
{
    public:
        virtual ~Prompt()   {}
        virtual Json::PromptMessages execute(Json::ArgumentValues const& arguments) = 0;
};

class Resource: public Json::Resource
{
};

class Server: public Reactor
{
    ServerArgs              args;
    ActionTransport         transport;
    std::vector<Prompt*>    prompts;
    public:
        Server(ServerArgs&& args, Transport& transport);

        void addPrompt(Prompt& prompt);
        void addResource(Resource& resource);

    private:
        std::optional<Json::Capability> buildCapabilityPrompt() const;
};

}

#endif
