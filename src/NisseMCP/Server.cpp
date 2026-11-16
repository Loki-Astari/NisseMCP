#include "Server.h"
#include "JsonPrompt.h"
#include "JsonCommon.h"
#include "JsonRPC.h"
#include "Transport.h"
#include "JsonDiscovery.h"

using namespace ThorsAnvil::Nisse::MCP;

template<typename R, typename T>
std::optional<R> Server::buildCapability(ServerArgs const& args, std::vector<T*> const& data)
{
    return data.empty()
        ? std::optional<R>{}
        : R{.listChanged = args.promptUpdateNotify};
}

Server::Server(ServerArgs&& inArgs, Transport& transport)
    : Reactor{transport}
    , args{std::move(inArgs)}
    , transport{transport}
{
    if (args.supported.size() == 0) {
        args.supported.emplace_back(Version::v2026_07_28);
    }
    std::sort(std::begin(args.supported), std::end(args.supported));

    addAction<Json::DiscoverRequest>([&](Json::RequestParams&& /*param*/, ActionTransport<Json::DiscoverRequest>& transport)
    {
        static Json::DiscoverResult    result
        {
            .resultType         = Json::ResultType::complete,
            .supportedVersions  = args.supported,
            .capabilities       = {
                .prompts = buildCapability<Json::Capability>(args, prompts),
                .tools = {},
                .resources = buildCapability<Json::CapabilityResource>(args, resources)
            },
            ._meta              = Json::ResultMetaObject{
                .serverInfo = Json::Implementation{
                    .name = args.name,
                    .version = args.version
                }
            },
            .instructions       = args.instructions,
            .ttlMs              = args.ttlMs,
            .cacheScope         = Json::CacheScope::Public
        };
        transport.sendResponse(result);
    });

    addAction<Json::PromptList>([&](Json::PaginatedRequestParams&& param, ActionTransport<Json::PromptList>& transport)
    {
        transport.sendResponse(getList<Json::PromptList, ServerType::Prompt>(param, prompts));
    });
    addAction<Json::ToolList>([&](Json::PaginatedRequestParams&& param, ActionTransport<Json::ToolList>& transport)
    {
        transport.sendResponse(getList<Json::ToolList, ServerType::Tool>(param, tools));
    });
    addAction<Json::ResourceList>([&](Json::PaginatedRequestParams&& param, ActionTransport<Json::ResourceList>& transport)
    {
        transport.sendResponse(getList<Json::ResourceList, ServerType::Resource>(param, resources));
    });
    addAction<Json::ResourceTemplatesList>([&](Json::PaginatedRequestParams&& param, ActionTransport<Json::ResourceTemplatesList>& transport)
    {
        transport.sendResponse(getList<Json::ResourceTemplatesList, ServerType::Resource>(param, resTemplates));
    });

    addAction<Json::PromptGet>([&](Json::GetPromptRequestParams&& param, ActionTransport<Json::PromptGet>& transport)
    {
        auto find = std::find_if(std::begin(prompts), std::end(prompts), [&](ServerType::Prompt const* prompt){return prompt->name == param.name;});
        if (find == std::end(prompts)) {
            throw MCP::MCPInvalidParam{"Unknown Prompt: no_such_promp"sv, LogInfoInternal{"me", param.name}};
        }
        ServerType::Prompt& prompt = *(*find);
        transport.sendResponse(Json::GetPromptResult{{}, Json::ResultType::complete, prompt.description, prompt.execute(param.arguments.value())});
    });
    addAction<Json::ResourceRead>([&](Json::ReadResourceRequestParams&& param, ActionTransport<Json::ResourceRead>& transport)
    {
        ServerType::TemplateValueMap    values;

        auto findRes = std::find_if(std::begin(resources), std::end(resources), [&param, &values](auto res){return res->checkEqual(param.uri, values);});
        if (findRes != std::end(resources)) {
            ServerType::Resource& resource = *(*findRes);
            SimpleResourceReader   resourceReader;
            resource.getResource(resourceReader, values);
            transport.sendResponse(Json::ReadResourceResult{{}, Json::ResultType::complete, 60000, Json::CacheScope::Public, std::move(resourceReader).getContent()});
            return;
        }

        auto findTemp = std::find_if(std::begin(resTemplates), std::end(resTemplates), [&param, &values](auto res){return res->checkEqual(param.uri, values);});
        if (findTemp != std::end(resTemplates)) {
            ServerType::Resource& resource = *(*findTemp);
            SimpleResourceReader   resourceReader;
            resource.getResource(resourceReader, values);
            transport.sendResponse(Json::ReadResourceResult{{}, Json::ResultType::complete, 60000, Json::CacheScope::Public, std::move(resourceReader).getContent()});
            return;
        }

        throw MCP::MCPInvalidParam{"Resource not found"sv, LogInfoInternal{"me", param.uri}};
    });

}

void Server::addPrompt(ServerType::Prompt& prompt)
{
    prompts.emplace_back(&prompt);
    if (args.promptUpdateNotify && isRunning()) {
        transport.sendNotification<Json::PromptListChangedNotification>(Json::NotificationParams{});
    }
}

void Server::addTool(ServerType::Tool& tool)
{
    tools.emplace_back(&tool);
    if (args.promptUpdateNotify && isRunning()) {
        transport.sendNotification<Json::PromptListChangedNotification>(Json::NotificationParams{});
    }
}

void Server::addResource(ServerType::Resource& resource)
{
    std::vector<ServerType::Resource*>& dst = resource.isTemplate() ? resources : resTemplates;

    dst.emplace_back(&resource);
    if (args.resourceUpdateNotify && isRunning()) {
        transport.sendNotification<Json::ResourceListChangedNotification>(Json::NotificationParams{});
    }
}

class PathChecker
{
    std::vector<std::string>    prefix;
    std::vector<std::string>    variable;

    public:
        PathChecker(std::string_view uri)
        {
            std::size_t const size = std::size(uri);
            std::size_t next = 0;
            std::size_t varb = std::min(size, uri.find('{', next));
            std::size_t vare = std::min(size, uri.find('}', varb));
            if (varb == std::size(uri)) {
                return;
            }
            while (next != size) {

                prefix.emplace_back(uri.substr(next, varb - next));
                if (vare == size) {
                    throw std::runtime_error("Invalid Template URI. No closing brace");
                }
                if (varb != size) {
                    variable.emplace_back(uri.substr(varb + 1, vare - varb - 2));
                }

                next = std::min(size, vare + 1);
                varb = std::min(size, uri.find('{', next));
                vare = std::min(size, uri.find('}', varb));
            }

            if (std::size(prefix) == std::size(variable)) {
                prefix.emplace_back("");
            }
        }
        bool isTemplate() const
        {
            return prefix.size() == 0;
        }
        bool match(std::string_view uri, ServerType::TemplateValueMap& valueMap) const
        {
            if (!uri.starts_with(prefix[0])) {
                return false;
            }
            if (!uri.ends_with(prefix.back())) {
                return false;
            }

            std::size_t varb = std::size(prefix[0]);
            ServerType::TemplateValueMap  result;

            for (std::size_t loop = 0; loop < std::size(variable) - 1; ++loop) {

                std::size_t vare = uri.find(prefix[loop + 1], varb + 1);
                if (vare == std::string_view::npos) {
                    return false;
                }
                result[variable[loop]] = uri.substr(varb, vare - varb);
                varb = vare + std::size(prefix[loop + 1]);
            }
            std::size_t vare = std::size(uri) - std::size(prefix.back());
            result[variable.back()] = uri.substr(varb, vare - varb);

            valueMap.swap(result);

            return true;
        }
};

ServerType::Resource::Resource(std::string_view uriParam)
{
    PathChecker   pathChecker{uriParam};

    if (!pathChecker.isTemplate()) {
        pathMatcher = [uriName = std::string{uriParam}](std::string_view uri, TemplateValueMap&) {return uriName == uri;};
        aTemplate = false;
        uri = uriParam;
        uriTemplate = {};
    }
    else {
        pathMatcher = [pathChecker = std::move(pathChecker)](std::string_view uri, TemplateValueMap& valueMap) {return pathChecker.match(uri, valueMap);};
        aTemplate = true;
        uri = {};
        uriTemplate = uriParam;
    }
}
