#ifndef THORSANVIL_NISSE_MCP_SERVER_H
#define THORSANVIL_NISSE_MCP_SERVER_H

#include "NisseMCPConfig.h"
#include "Common.h"
#include "DataDiscovery.h"
#include "DataPrompt.h"
#include "DataTool.h"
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

struct ServerArgs
{
    std::string             name;
    std::string             version;
    std::string             instructions;
    std::vector<Version>    supported;
    long                    ttlMs;
    bool                    promptUpdateNotify;
    bool                    resourceUpdateNotify;
    bool                    toolUpdateNotify;

    public:
        ServerArgs(std::string_view name, std::string_view version, std::string_view instructions = "")
            : name{name}
            , version{version}
            , instructions{instructions}
            , ttlMs{360000}
            , promptUpdateNotify{true}
            , resourceUpdateNotify{true}
            , toolUpdateNotify{true}
        {}
        ServerArgs&& addSupportedVersion(Version v)                     {supported.emplace_back(v);return std::move(*this);}
        template<typename Rep, typename Period>
        ServerArgs&& setTTL(std::chrono::duration<Rep, Period> time)    {ttlMs = std::chrono::duration_cast<std::chrono::milliseconds>(time).count(); return std::move(*this);}
        ServerArgs&& disablePromptUpdateNotify()                        {promptUpdateNotify=false;return std::move(*this);}
        ServerArgs&& disableToolUpdateNotify()                          {toolUpdateNotify=false;return std::move(*this);}
        ServerArgs&& disableResourceUpdateNotify()                      {resourceUpdateNotify=false;return std::move(*this);}
};

namespace ServerType
{
class Prompt: public Data::Prompt
{
    public:
        virtual ~Prompt()   {}
        virtual Data::PromptMessages execute(Data::ArgumentValues const& arguments) const = 0;
};

class Tool: public Data::Tool
{
        static const Data::MapJSONObject    defaultArguments;
    public:
        virtual ~Tool()     {}
        virtual void call(ServerToolTransport& toolTransport, Data::MapPODValue const& values) = 0;
        bool validateArguments(ServerToolTransport& toolTransport, Data::MapPODValue& values) const;
    private:
        bool validateType(ServerToolTransport& toolTransport, std::string const& argumentName, Data::PODValue const& argumentValue, Data::Property const& property) const;
        bool validateNull(ServerToolTransport& toolTransport, std::string const& argumentName, Data::Property const& property) const;
        bool validateBool(ServerToolTransport& toolTransport, std::string const& argumentName, bool const& value, Data::Property const& property) const;
        bool validateString(ServerToolTransport& toolTransport, std::string const& argumentName, std::string const& value, Data::Property const& property) const;
        bool validateInteger(ServerToolTransport& toolTransport, std::string const& argumentName, long const& value, Data::Property const& property) const;
        bool validateNumber(ServerToolTransport& toolTransport, std::string const& argumentName, double const& value, Data::Property const& property) const;
        bool validateObject(ServerToolTransport& toolTransport, std::string const& argumentName, Data::JSONObject const& value, Data::Property const& property) const;
        bool validateArray(ServerToolTransport& toolTransport, std::string const& argumentName, Data::JSONObject const& value, Data::Property const& property) const;

        bool validateURI(ServerToolTransport& toolTransport, std::string const& argumentName, std::string const& value) const;
};

class Resource: public Data::Resource
{
    PathChecker pathChecker;
    public:
        Resource(std::string_view uriValue)
            : pathChecker{uriValue}
        {
            if (pathChecker.isTemplate()) {
                uriTemplate = uriValue;
            }
            else {
                uri = uriValue;
            }
        }
        virtual ~Resource()  {}
        virtual void getResource(ServerResourceTransport& resourceTransport, MapTemplateValue const& val) const = 0;

        bool isTemplate()                                               const {return pathChecker.isTemplate();}
        bool matchURL(std::string_view uri, MapTemplateValue& valueMap) const {return pathChecker.match(uri, valueMap);}
};

}

class Server: public Reactor
{
    ServerArgs                              args;
    Transport&                              transport;
    std::vector<ServerType::Prompt*>        prompts;
    std::vector<ServerType::Tool*>          tools;
    std::vector<ServerType::Resource*>      resources;
    std::vector<ServerType::Resource*>      resTemplates;

    public:
        Server(ServerArgs&& args, Transport& transport);

        void addPrompt(ServerType::Prompt& prompt);
        void addTool(ServerType::Tool& tool);
        void addResource(ServerType::Resource& resource);

    private:
        template<typename R, typename T>
        static std::optional<R> buildCapability(std::vector<T*> const& data, bool updateNotify);
        static std::optional<Data::CapabilityResource> buildCapabilityResource(std::vector<ServerType::Resource*> const& resources, std::vector<ServerType::Resource*> const& templateResources, bool updateNotify);


        template<typename Action, typename Source>
        typename Action::Response getList(Data::PaginatedRequestParams const& param, std::vector<Source*> const& source)
        {
            std::size_t cursor = std::stoul(param.cursor.value_or("0"));
            std::vector<std::reference_wrapper<typename Action::List>>   local;
            static const std::size_t localBlockSize = 5;

            const std::size_t start = cursor;
            const std::size_t end   = std::min(start + localBlockSize, source.size());
            std::size_t loop = start;

            // Note: This version assumes all object are added to the list.
            //       When we add sessions then there may resource that are not available to all resources.
            //       May need to add filter functionality here.
            for (; loop < end; ++loop) {
                local.emplace_back(*source[loop]);
            }

            // Note: If we add filter functionality then continue adding to loop if items can be removed.
            //       This may reduce the number of calls from the client.
            return {local, Data::ResultType::complete, loop >= source.size() ? OptString{} : std::to_string(loop), Data::CacheScope::Public, 600000, {}};
        }
};

}

#endif
