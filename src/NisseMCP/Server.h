#ifndef THORSANVIL_NISSE_MCP_SERVER_H
#define THORSANVIL_NISSE_MCP_SERVER_H

#include <sstream>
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

class ResourceReader
{
    public:
        virtual ~ResourceReader()   {}
        std::ostream& getOutput(std::string_view uri, Json::ResourceContentType type)   {return getOutput(uri, type, Json::resourceContentTypeDefaultMimeType[type]);}
        virtual std::ostream& getOutput(std::string_view uri, Json::ResourceContentType type, std::string_view mimeType)    = 0;
};
class SimpleResourceReader: public ResourceReader
{
    struct SimpleBlock
    {
        Json::ResourceContentType   type;
        std::stringstream           output;
        SimpleBlock(Json::ResourceContentType type)
            : type{type}
        {}
    };
    std::map<std::string, SimpleBlock>      streams;
    Json::TextBlobResourceContents          contents;
    public:
        virtual std::ostream& getOutput(std::string_view uri, Json::ResourceContentType type, std::string_view mimeType) override
        {
            contents.emplace_back(Json::TextBlobResourceContent{std::string{uri}, std::string{mimeType}, {}, {}, {}});
            auto value = streams.insert_or_assign(std::string{uri}, type);

            return value.first->second.output;
        }

        Json::TextBlobResourceContents getContent() &&
        {
            for (auto& c: contents) {
                auto find = streams.find(c.uri);
                if (find == std::end(streams)) {
                    // TODO Error
                    break;
                }
                if (find->second.type == Json::Text) {
                    c.text = std::move(find->second.output).str();
                }
                else {
                    c.blob = std::move(find->second.output).str();
                }
            }
            return std::move(contents);
        }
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

using TemplateValueMap = std::map<std::string, std::string>;
class Resource: public Json::Resource
{
    std::function<bool(std::string_view uri,TemplateValueMap&)>   pathMatcher;
    bool                                        aTemplate;
    public:
        Resource(std::string_view uri);
        virtual ~Resource()  {}
        virtual void getResource(ResourceReader& reader, TemplateValueMap const& val) = 0;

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
