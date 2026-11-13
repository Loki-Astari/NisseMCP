#ifndef THORSANVIL_NISSE_MCP_CLIENT_H
#define THORSANVIL_NISSE_MCP_CLIENT_H

#include "NisseMCPConfig.h"
#include "Reactor.h"
#include "SerializableId.h"
#include "Transport.h"

#include "JsonDiscovery.h"
#include "JsonPrompt.h"
#include "JsonTool.h"
#include "JsonResource.h"

#include "ThorsSocket/SocketStream.h"

#include <chrono>
#include <initializer_list>
#include <string_view>
#include <functional>
#include <thread>

namespace ThorsAnvil::Nisse::MCP
{

class Client;
class ClientArgsBuilder;
class ClientArgs
{
    friend class Client;
    friend class ClientArgsBuilder;
    Type                type = Type::Invalid;
    std::string         appPath;
    Strings             appArgs;
    std::string         host;
    int                 port;
    std::string         token;

    Versions            supportedVersions;
    bool                autoUpdateExpiredCache  = true;

    ClientArgs(Type type)
        : type(type)
    {}
    public:
        ClientArgs& operator=(ClientArgs&&) = default;
        ClientArgs(ClientArgs&&)            = default;
        ClientArgs()
            : ClientArgs(Type::Invalid)
        {}
};
using VersionL = std::initializer_list<Version>;
class ClientArgsBuilder
{
    ClientArgs  output;
    public:
        ClientArgsBuilder() = default;
        ClientArgsBuilder&& setApp(std::string_view app, StringsIL args)    {output.type = Type::Local;output.appPath = app; output.appArgs = args;return std::move(*this);}
        ClientArgsBuilder&& appendArgs(StringsIL args)                      {std::copy(std::begin(args), std::end(args), std::back_inserter(output.appArgs));return std::move(*this);}
        ClientArgsBuilder&& setService(std::string_view host, int port, std::string_view token)    {output.type = Type::Server;output.host = host; output.port = port; output.token = token; return std::move(*this);}

        ClientArgsBuilder&& addVersion(Version versions)            {output.supportedVersions.emplace_back(versions);   return std::move(*this);}
        ClientArgsBuilder&& addVersion(VersionL versions)           {std::copy(std::begin(versions), std::end(versions), std::back_inserter(output.supportedVersions));  return std::move(*this);}
        ClientArgsBuilder&& disableAutoUpdate()                     {output.autoUpdateExpiredCache = false;return std::move(*this);}
        ClientArgs&& build()
        {
            if (output.type == Type::Invalid) {
                throw std::runtime_error("Invalid Type");
            }
            return std::move(output);
        }
};

// For simplicity this Client is designed for a single use scenarios.
// Once I understand MCP better I may add a "MultiClient" class to handle scenarios where a client
// handles multiple "authorization contexts".

namespace ClientType
{
struct ServerInfo
{
    using DurationMilliSecs = std::chrono::milliseconds;

    Json::Icons                 icons;
    std::string                 name;
    std::string                 title;
    std::string                 version;
    std::string                 description;
    std::string                 websiteUrl;
    std::string                 instructions;
    bool                        prompts;
    bool                        tools;
    bool                        resources;
    DurationMilliSecs           ttl;
};
struct Prompt
{
    std::string                 name;
    std::string                 title;
    std::string                 description;
    Json::Icons                 icons;
    Json::PromptArguments       arguments;

    Prompt(Json::Prompt&& from)
        : name{std::move(from.name)}
    {
        if (from.title.has_value()) {
            title   = std::move(from.title.value());
        }
        if (from.description.has_value()) {
            description = std::move(from.description.value());
        }
        if (from.icons.has_value()) {
            icons = std::move(from.icons.value());
        }
        if (from.arguments.has_value()) {
            arguments = std::move(from.arguments.value());
        }
    }
};
using Prompts = std::vector<Prompt>;
struct Tool
{
    Json::Icons                 icons;
    std::string                 name;
    std::string                 title;
    std::string                 description;
    Json::InputSchema           inputSchema;
    Json::OptOutputSchema       outputSchema;
    Json::OptToolAnnotations    annotations;

    Tool(Json::Tool&& from)
        : name{std::move(from.name)}
        , inputSchema{std::move(from.inputSchema)}
    {
        if (from.icons.has_value()) {
            icons = std::move(from.icons.value());
        }
        if (from.title.has_value()) {
            title = std::move(from.title.value());
        }
        if (from.description.has_value()) {
            description = std::move(from.description.value());
        }
        if (from.outputSchema.has_value()) {
            outputSchema = std::move(from.outputSchema.value());
        }
        if (from.annotations.has_value()) {
            annotations = std::move(from.annotations.value());
        }
    }
};
using Tools = std::vector<Tool>;

struct Resource
{
    Json::Icons                 icons;
    std::string                 name;
    std::string                 title;
    std::string                 uri;
    std::string                 description;
    std::string                 mimeType;
    Json::Annotations           annotations;
    long                        size;

    Resource(Json::Resource&& from)
        : name{std::move(from.name)}
        , uri{std::move(from.uri)}
    {
        if (from.icons.has_value()) {
            icons = std::move(from.icons.value());
        }
        if (from.title.has_value()) {
            title = std::move(from.title.value());
        }
        if (from.description.has_value()) {
            description = std::move(from.description.value());
        }
        if (from.mimeType.has_value()) {
            mimeType = std::move(from.mimeType.value());
        }
        if (from.annotations.has_value()) {
            annotations = std::move(from.annotations.value());
        }
        if (from.size.has_value()) {
            size = std::move(from.size.value());
        }
    }
};
using Resources = std::vector<Resource>;
struct ResTemplate
{
    Json::Icons                 icons;
    std::string                 name;
    std::string                 title;
    std::string                 uriTemplate;
    std::string                 description;
    std::string                 mimeType;
    Json::Annotations           annotations;

    ResTemplate(Json::ResourceTemplate&& from)
        : name{std::move(from.name)}
        , uriTemplate{std::move(from.uriTemplate)}
    {
        if (from.icons.has_value()) {
            icons = std::move(from.icons.value());
        }
        if (from.title.has_value()) {
            title = std::move(from.title.value());
        }
        if (from.description.has_value()) {
            description = std::move(from.description.value());
        }
        if (from.mimeType.has_value()) {
            mimeType = std::move(from.mimeType.value());
        }
        if (from.annotations.has_value()) {
            annotations = std::move(from.annotations.value());
        }
    }
};
using ResTemplates = std::vector<ResTemplate>;
}

enum CahceState {Discovered, DiscoveredButOutdated};
// Note: If you update this update the 5 in CacheInfos
enum CachedData {Discovery, PromptList, ToolList, ResourceList, ResTemplateList};
using Time = std::chrono::time_point<std::chrono::system_clock>;
struct CacheInfo
{
    bool        serverNotify    = false;           // If the server will notify us of changes.
    bool        forceUpdate     = false;            // If the user has asked us to automatically fetch on expirey (TODO)
    Time        expires         = std::chrono::system_clock::now();
};
using CacheInfos = std::array<CacheInfo, 5>;

enum ClientFailState {OK, Init, ResultTypeNotComplete, NoVersionOverlap};
class Client
{
    // Connection.
    ThorsAnvil::ThorsSocket::SocketStream   application;
    Transport                   transport;
    Reactor                     reactor;
    std::thread                 reactorThread;


    Versions                    requestedVersion;
    Version                     currentVersion;

    // Cache State of serverInfo
    CacheInfos                  cacheState;

    ClientType::ServerInfo      serverInfo;
    ClientType::Prompts         prompts;
    ClientType::Tools           tools;
    ClientType::Resources       resources;
    ClientType::ResTemplates    resTemplate;
    ClientFailState             state;

    public:
        Client(ClientArgs&& args);
        ~Client();

        CahceState                      checkState(CachedData data)   const   {return cacheExpired(data) ? DiscoveredButOutdated : Discovered;}
        Version                         getProtocolVersion()                  {return currentVersion;}
        // Const verions of getters simply return reference to the data.
        ClientType::ServerInfo const&   getServerInfo()               const   {return serverInfo;}
        ClientType::Prompts const&      getPrompts()                  const   {return prompts;}
        ClientType::Tools const&        getTools()                    const   {return tools;}
        ClientType::Resources const&    getResources()                const   {return resources;}
        ClientType::ResTemplates const& getResTemplate()              const   {return resTemplate;}
        // Note the non-const version has a parameter so you can't accidentally call it expecting the const version.
        // But they may also retrieve the data from the server.
        ClientType::ServerInfo const&   getServerInfo(bool force)             {if (force || cacheExpired(Discovery))        {retrieveFromServer(Discovery);}                            return serverInfo;}
        ClientType::Prompts const&      getPrompts(bool force)                {if (force || cacheExpired(PromptList))       {prompts.clear();   retrieveFromServer(PromptList);}        return prompts;}
        ClientType::Tools const&        getTools(bool force)                  {if (force || cacheExpired(ToolList))         {tools.clear();     retrieveFromServer(ToolList);}          return tools;}
        ClientType::Resources const&    getResources(bool force)              {if (force || cacheExpired(ResourceList))     {resources.clear(); retrieveFromServer(ResourceList);}      return resources;}
        ClientType::ResTemplates const& getResTemplate(bool force)            {if (force || cacheExpired(ResTemplateList))  {resTemplate.clear(); retrieveFromServer(ResTemplateList);} return resTemplate;}

        // sync retrieval TODO
        void retrieveFromServer(CachedData data);

        // async retrieval
        void retrieveFromServerDiscovery(std::function<void()>&& followup);
        void retrieveFromServerPromptList(std::function<void()>&& followup, OptString cursor = {});
        void retrieveFromServerToolList(std::function<void()>&& followup, OptString cursor = {});
        void retrieveFromServerResourceList(std::function<void()>&& followup, OptString cursor = {});
        void retrieveFromServerResTemplateList(std::function<void()>&& followup, OptString cursor = {});
    private:
        Version findMaximumSharedVersion(Versions const& client, Versions const& server);
        void error(OptSerializableId id, int code);
        bool cacheExpired(CachedData data)      const   {return cacheState[data].expires >= std::chrono::system_clock::now();}


        static ThorsAnvil::ThorsSocket::SocketStream buildApplication(ClientArgs& args);
};

}

#endif
