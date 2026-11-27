#ifndef THORSANVIL_NISSE_MCP_SERVER_H
#define THORSANVIL_NISSE_MCP_SERVER_H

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
        virtual bool                 hasCompletion() const {return false;}
        virtual bool                 complete(Data::PromptReference const&, Data::CompleteRequestParams&, ActionTransport<Action::CompletionComplete>&) {return false;}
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
        virtual bool hasCompletion() const {return false;}
        virtual bool complete(Data::ResourceTemplateReference const&, Data::CompleteRequestParams&, ActionTransport<Action::CompletionComplete>&)    {return false;}

        bool isTemplate()                                               const {return pathChecker.isTemplate();}
        bool matchURL(std::string_view uri, MapTemplateValue& valueMap) const {return pathChecker.match(uri, valueMap);}
};

}

class Server: public Reactor
{
    friend struct CompletionCaller;

    ServerArgs                              args;
    Transport&                              transport;
    std::vector<ServerType::Prompt*>        prompts;
    std::vector<ServerType::Tool*>          tools;
    std::vector<ServerType::Resource*>      resources;
    std::vector<ServerType::Resource*>      resTemplates;
    std::vector<ServerType::Prompt*>        promptCompletion;
    std::vector<ServerType::Resource*>      resTemplCompletion;

    public:
        Server(ServerArgs&& args, Transport& transport);

        void addPrompt(ServerType::Prompt& prompt);
        void addTool(ServerType::Tool& tool);
        void addResource(ServerType::Resource& resource);

    private:
        template<typename R, typename T>
        static std::optional<R> buildCapability(std::vector<T*> const& data, bool updateNotify);
        template<typename R, typename T1, typename T2 = T1>
        static std::optional<R> buildCapability(std::vector<T1*> const& data1, std::vector<T2*> const& data2, bool updateNotify);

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

        void discoverRequest(Data::RequestParams&& param, ActionTransport<Action::DiscoverRequest>& transport);
        void promptList(Data::PaginatedRequestParams&& param, ActionTransport<Action::PromptList>& transport);
        void toolList(Data::PaginatedRequestParams&& param, ActionTransport<Action::ToolList>& transport);
        void resourceList(Data::PaginatedRequestParams&& param, ActionTransport<Action::ResourceList>& transport);
        void resourceTemplateList(Data::PaginatedRequestParams&& param, ActionTransport<Action::ResourceTemplatesList>& transport);
        void promptGet(Data::GetPromptRequestParams&& param, ActionTransport<Action::PromptGet>& transport);
        void readResouce(Data::ReadResourceRequestParams&& param, ActionTransport<Action::ResourceRead>& transport);
        void toolCall(Data::CallToolRequestParams&& param, ActionTransport<Action::ToolCall>& transport);
        void completionCompletePrompt(Data::PromptReference const& promptRef, Data::CompleteRequestParams& param, ActionTransport<Action::CompletionComplete>& transport);
        void completionCompleteRefTemp(Data::ResourceTemplateReference const& resTempRef, Data::CompleteRequestParams& param, ActionTransport<Action::CompletionComplete>& transport);
};

struct CompletionCaller
{
    using Action = ActionTransport<Action::CompletionComplete>;

    Server&                         server;
    Data::CompleteRequestParams&    param;
    Action&                         transport;

    CompletionCaller(Server& server, Data::CompleteRequestParams& param, Action& transport)
        : server{server}
        , param{param}
        , transport{transport}
    {}

    void operator()(Data::PromptReference const& promptRef)             {server.completionCompletePrompt(promptRef, param, transport);}
    void operator()(Data::ResourceTemplateReference const& resTempRef)  {server.completionCompleteRefTemp(resTempRef, param, transport);}
};


}

#endif
