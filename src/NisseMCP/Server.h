#ifndef THORSANVIL_NISSE_MCP_SERVER_H
#define THORSANVIL_NISSE_MCP_SERVER_H

#include "NisseMCPConfig.h"
#include "Common.h"
#include "Reactor.h"
#include "JsonContent.h"
#include "JsonDiscovery.h"
#include "JsonPrompt.h"
#include "JsonTool.h"
#include "JsonResource.h"

#include "ThorSerialize/JsonThor.h"

#include <sstream>
#include <string>

namespace ThorsAnvil::Nisse::MCP
{

class ResourceReader;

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
        virtual Json::PromptMessages execute(Json::ArgumentValues const& arguments) const = 0;
};

class ToolReader
{
    ActionTransport<Json::ToolCall>&    transport;
    Json::ContentBlocks                 content;
    public:
        ToolReader(ActionTransport<Json::ToolCall>& transport)
            : transport{transport}
        {}
        bool isOk() const {return !transport.hasReplied();}
        Json::ContentBlocks getContent() &&
        {
            return std::move(content);
        }

        void sendContent(Json::ContentBlock&& data)
        {
            content.emplace_back(std::move(data));
        }

        template<typename T>
        void sendStructuredData(T&& data)
        {
            std::stringstream  content;
            content << ThorsAnvil::Serialize::jsonExporter(data);

            transport.sendResponse(Json::CallToolResult<T>
            {
                ._meta              = {},
                .resultType         = Json::ResultType::complete,
                .content            = {Json::TextContent{std::move(content).str(), {}, {}}},
                .structuredContent  = std::move(data),
                .isError            = {}
            });
        }
};

class Tool: public Json::Tool
{
        static const Json::MapJSONObject    defaultArguments;
    public:
        virtual ~Tool()     {}
        virtual void call(ToolReader& reader, Json::MapJSONObject const& arguments) const = 0;

        void callTool(ActionTransport<Json::ToolCall>& transport, ToolReader& reader, Json::OptMapJSONObject const& inputArguments)
        {
            Json::MapJSONObject const&          arguments = inputArguments.has_value() ? inputArguments.value() : defaultArguments;
            try
            {
                this->call(reader, arguments);
            }
            catch (std::exception const& e)
            {
                transport.sendResponse(Json::CallToolResult<std::optional<int>>
                {
                    ._meta              = {},
                    .resultType         = Json::ResultType::complete,
                    .content            = {Json::TextContent{.text = std::format("Tool Exception: {}", e.what())}},
                    .structuredContent  = {},
                    .isError            = true
                });
            }
            catch (...)
            {
                transport.sendResponse<Json::CallToolResult<std::optional<int>>>(
                {
                    ._meta              = {},
                    .resultType         = Json::ResultType::complete,
                    .content            = {Json::TextContent{.text = "Tool Exception: Unknown"}},
                    .structuredContent  = {},
                    .isError            = true
                });
            }
        }
};

class Resource: public Json::Resource
{
    std::function<bool(std::string_view uri,TemplateValueMap&)>   pathMatcher;
    bool                                        aTemplate;
    public:
        Resource(std::string_view uri);
        virtual ~Resource()  {}
        virtual void getResource(ResourceReader& reader, TemplateValueMap const& val) const = 0;

        bool checkEqual(std::string_view uri, TemplateValueMap& valueMap)   const {return pathMatcher(uri, valueMap);}
        bool isTemplate()                                                   const {return aTemplate;}
};

}

class Server: public Reactor
{
    ServerArgs                              args;
    Transport&                              transport;
    std::vector<ServerType::Prompt*>        prompts;
    std::vector<ServerType::Tool*>          tools;
    std::vector<ServerType::Resource*>      resources;
    std::vector<ServerType::Resource*>   resTemplates;

    public:
        Server(ServerArgs&& args, Transport& transport);

        void addPrompt(ServerType::Prompt& prompt);
        void addTool(ServerType::Tool& tool);
        void addResource(ServerType::Resource& resource);

    private:
        template<typename R, typename T>
        static std::optional<R> buildCapability(ServerArgs const& args, std::vector<T*> const& data);


        template<typename Action, typename Source>
        typename Action::Response getList(Json::PaginatedRequestParams const& param, std::vector<Source*> const& source)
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
            return {local, Json::ResultType::complete, loop >= source.size() ? OptString{} : std::to_string(loop), Json::CacheScope::Public, 600000, {}};
        }
};

}

#endif
