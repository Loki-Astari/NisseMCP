#ifndef THORSANVIL_NISSE_MCP_SERVER_H
#define THORSANVIL_NISSE_MCP_SERVER_H

#include <string>
#include "NisseMCPConfig.h"
#include "Common.h"
#include "Reactor.h"
#include "JsonDiscovery.h"
#include "JsonPrompt.h"
#include "JsonTool.h"
#include "JsonResource.h"
#include "ThorSerialize/JsonThor.h"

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
    bool                    resourceUpdateNotify;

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
        ServerArgs&& disableResourceUpdateNotify()                      {resourceUpdateNotify=false;return std::move(*this);}
};

namespace ServerType
{
class Prompt: public Json::Prompt
{
    public:
        virtual ~Prompt()   {}
        virtual Json::PromptMessages execute(Json::ArgumentValues const& arguments) = 0;
};

class Tool: public Json::Tool
{
};

class Resource: public Json::Resource
{
};

class ResTemplate: public Json::ResourceTemplate
{
};

}

class Server: public Reactor
{
    ServerArgs                              args;
    Transport&                              transport;
    std::vector<ServerType::Prompt*>        prompts;
    std::vector<ServerType::Tool*>          tools;
    std::vector<ServerType::Resource*>      resources;
    std::vector<ServerType::ResTemplate*>   resTemplates;

    public:
        Server(ServerArgs&& args, Transport& transport);

        void addPrompt(ServerType::Prompt& prompt);
        void addTool(ServerType::Tool& tool);
        void addResource(ServerType::Resource& resource);
        void addResTemplate(ServerType::ResTemplate& resTemplate);

    private:
        std::optional<Json::Capability> buildCapabilityPrompt() const;


        template<typename Action, typename Source>
        typename Action::Response getList(Json::PaginatedRequestParams const& param, std::vector<Source*> const& source)
        {
            std::size_t cursor = std::stoul(param.cursor.value_or("0"));
            std::vector<std::reference_wrapper<typename Action::List>>   local;
            static const std::size_t localBlockSize = 5;

            const std::size_t start = cursor * localBlockSize;
            const std::size_t end   = std::min(start + localBlockSize, source.size());
            std::size_t loop = start;
            for (; loop < end; ++loop) {
                local.emplace_back(*source[loop]);
            }
            return {local, Json::ResultType::complete, loop >= prompts.size() ? "" : std::to_string(cursor + 1), Json::CacheScope::Public, 600000, {}};
        }
};

}

#endif
