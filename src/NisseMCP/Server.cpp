#include "Server.h"
#include "ActionPrompt.h"
#include "ActionDiscovery.h"
#include "ActionResource.h"
#include "ActionTool.h"
#include "DataCommon.h"
#include "JsonRPC.h"
#include "Transport.h"
#include "ServerTransport.h"
#include "PathChecker.h"

using namespace ThorsAnvil::Nisse::MCP;
using namespace std::string_literals;

const Data::MapJSONObject    ServerType::Tool::defaultArguments;

template<typename R, typename T>
std::optional<R> Server::buildCapability(std::vector<T*> const& data, bool updateNotify)
{
    return data.empty()
        ? std::optional<R>{}
        : R{.listChanged = updateNotify};
}

Server::Server(ServerArgs&& inArgs, Transport& transport)
    : Reactor{transport}
    , args{std::move(inArgs)}
    , transport{transport}
{
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    if (args.supported.size() == 0) {
        args.supported.emplace_back(Version::v2026_07_28);
    }
    std::sort(std::begin(args.supported), std::end(args.supported), std::greater<Version>{});

    addAction<Action::DiscoverRequest>([&](Data::RequestParams&& /*param*/, ActionTransport<Action::DiscoverRequest>& transport)
    {
        Data::DiscoverResult    result
        {
            .resultType         = Data::ResultType::complete,
            .supportedVersions  = args.supported,
            .capabilities       = {
                .prompts = buildCapability<Data::Capability>(prompts, args.promptUpdateNotify),
                .tools = buildCapability<Data::Capability>(tools, args.toolUpdateNotify),
                .resources = buildCapability<Data::CapabilityResource>(resources, args.resourceUpdateNotify)
            },
            ._meta              = Data::ResultMetaObject{
                .serverInfo = Data::Implementation{
                    .name = args.name,
                    .version = args.version
                }
            },
            .instructions       = args.instructions,
            .ttlMs              = args.ttlMs,
            .cacheScope         = Data::CacheScope::Public
        };
        transport.sendResponse(result);
    });

    addAction<Action::PromptList>([&](Data::PaginatedRequestParams&& param, ActionTransport<Action::PromptList>& transport)
    {
        transport.sendResponse(getList<Action::PromptList, ServerType::Prompt>(param, prompts));
    });
    addAction<Action::ToolList>([&](Data::PaginatedRequestParams&& param, ActionTransport<Action::ToolList>& transport)
    {
        transport.sendResponse(getList<Action::ToolList, ServerType::Tool>(param, tools));
    });
    addAction<Action::ResourceList>([&](Data::PaginatedRequestParams&& param, ActionTransport<Action::ResourceList>& transport)
    {
        transport.sendResponse(getList<Action::ResourceList, ServerType::Resource>(param, resources));
    });
    addAction<Action::ResourceTemplatesList>([&](Data::PaginatedRequestParams&& param, ActionTransport<Action::ResourceTemplatesList>& transport)
    {
        transport.sendResponse(getList<Action::ResourceTemplatesList, ServerType::Resource>(param, resTemplates));
    });

    addAction<Action::PromptGet>([&](Data::GetPromptRequestParams&& param, ActionTransport<Action::PromptGet>& transport)
    {
        auto find = std::find_if(std::begin(prompts), std::end(prompts), [&](ServerType::Prompt const* prompt){return prompt->name == param.name;});
        if (find == std::end(prompts)) {
            throw MCP::MCPInvalidParam{"Unknown Prompt: no_such_promp"sv, LogInfoInternal{"me", param.name}};
        }
        ServerType::Prompt&         prompt = *(*find);
        transport.sendResponse(Data::GetPromptResult{{}, Data::ResultType::complete, prompt.description, prompt.execute(param.arguments.value_or(Data::ArgumentValues{}))});
    });
    addAction<Action::ResourceRead>([&](Data::ReadResourceRequestParams&& param, ActionTransport<Action::ResourceRead>& transport)
    {
        // TODO: Add session info to values.
        //       Probably need to pass some info.
        TemplateValueMapWithEnvironment    values;

        auto find = std::find_if(std::begin(resources), std::end(resources), [&param, &values](auto const& res){return res->matchURL(param.uri, values);});
        if (find == std::end(resources)) {
            find = std::find_if(std::begin(resTemplates), std::end(resTemplates), [&param, &values](auto const& res){return res->matchURL(param.uri, values);});
            if (find == std::end(resTemplates)) {
                throw MCP::MCPInvalidParam{"Resource not found"sv, LogInfoInternal{"me", param.uri}};
            }
        }

        ServerType::Resource&           resource = *(*find);
        SimpleServerResourceTransport   resourceTransport;
        resource.getResource(resourceTransport, values);
        transport.sendResponse(Data::ReadResourceResult{{}, Data::ResultType::complete, 60000, Data::CacheScope::Public, std::move(resourceTransport).getContent()});
    });
    addAction<Action::ToolCall>([&](Data::CallToolRequestParams&& param, ActionTransport<Action::ToolCall>& transport)
    {
        Data::PODValueMap     values;

        auto find = std::find_if(std::begin(tools), std::end(tools), [&param](auto const& tool){return param.name == tool->name;});
        if (find == std::end(tools)) {
            throw MCP::MCPInvalidParam{"Tool not found"sv, LogInfoInternal{"me", param.name}};
        }

        ServerType::Tool&           tool = *(*find);
        ServerToolTransport         toolTransport{transport};
        tool.callTool(transport, toolTransport, values, param.arguments);
        if (toolTransport.isOk()) {
            transport.sendResponse(Data::CallToolResult<std::optional<int>>{{}, Data::ResultType::complete, std::move(toolTransport).getContent(), {}, {}});
        }
    });

}

void Server::addPrompt(ServerType::Prompt& prompt)
{
    prompts.emplace_back(&prompt);
    if (args.promptUpdateNotify && isRunning()) {
        transport.sendNotification<Action::PromptListChangedNotification>(Data::NotificationParams{});
    }
}

void Server::addTool(ServerType::Tool& tool)
{
    tools.emplace_back(&tool);
    if (args.promptUpdateNotify && isRunning()) {
        transport.sendNotification<Action::PromptListChangedNotification>(Data::NotificationParams{});
    }
}

void Server::addResource(ServerType::Resource& resource)
{
    std::vector<ServerType::Resource*>& dst = !resource.isTemplate() ? resources : resTemplates;

    dst.emplace_back(&resource);
    if (args.resourceUpdateNotify && isRunning()) {
        transport.sendNotification<Action::ResourceListChangedNotification>(Data::NotificationParams{});
    }
}

void ServerType::Tool::callTool(ActionTransport<Action::ToolCall>& transport, ServerToolTransport& toolTransport, Data::PODValueMap& values, Data::OptMapJSONObject& arguments)
{
    try
    {
        extractParm(values, arguments);
        this->call(toolTransport, values);
    }
    catch (std::exception const& e)
    {
        transport.sendResponse(Data::CallToolResult<std::optional<int>>
        {
            ._meta              = {},
            .resultType         = Data::ResultType::complete,
            .content            = {Data::TextContent{.text = std::format("Tool Exception: {}", e.what())}},
            .structuredContent  = {},
            .isError            = true
        });
    }
    catch (...)
    {
        transport.sendResponse<Data::CallToolResult<std::optional<int>>>(
        {
            ._meta              = {},
            .resultType         = Data::ResultType::complete,
            .content            = {Data::TextContent{.text = "Tool Exception: Unknown"}},
            .structuredContent  = {},
            .isError            = true
        });
    }
}

bool ServerType::Tool::getBool(typename Data::MapJSONObject::value_type& arg) const
{
    std::string_view view = arg.second.getView();
    if (view == "true") {
        return true;
    }
    if (view == "false") {
        return false;
    }
    throw std::runtime_error(std::format("{}{}{}{}{}",
                                            "Invalid type: Expecting boolean. But parameter '",
                                            arg.first,
                                            "' has the value >",
                                            view,
                                            "<"));
}

void* ServerType::Tool::getNull(typename Data::MapJSONObject::value_type& arg) const
{
    std::string_view view = arg.second.getView();
    if (view == "null") {
        return static_cast<void*>(nullptr);
    }
    throw std::runtime_error(std::format("{}{}{}{}{}",
                                            "Invalid type: Expecting null. But parameter '",
                                            arg.first,
                                            "' has the value >",
                                            view,
                                            "<"));
}

std::string ServerType::Tool::getString(typename Data::MapJSONObject::value_type& arg) const
{
    std::string_view view = arg.second.getView();
    if (view.size() >= 2 && view[0] == '"' && view[view.size() - 1] == '"') {
        return std::string{view.substr(1, view.size() - 2)};
    }
    throw std::runtime_error(std::format("{}{}{}{}{}",
                                            "Invalid type: Expecting string. But parameter '",
                                            arg.first,
                                            "' has the value >",
                                            view,
                                            "<"));
}

long ServerType::Tool::getInt(typename Data::MapJSONObject::value_type& arg) const
{
    std::string_view view = arg.second.getView();
    long result;
    char const* viewStart = &view[0];
    char const* viewEnd   = &view[view.size()];
    auto [ptr, ec] = std::from_chars(viewStart, viewEnd, result);
    if (ec == std::errc() && ptr == viewEnd) {
        return result;
    }

    throw std::runtime_error(std::format("{}{}{}{}{}",
                                            "Invalid type: Expecting integer. But parameter '",
                                            arg.first,
                                            "' has the value >",
                                            view,
                                            "<"));
}

Data::JSONObject ServerType::Tool::getArray(typename Data::MapJSONObject::value_type& arg) const
{
    std::string_view view = arg.second.getView();
    if (view.size() >= 2 && view[0] == '[' && view[view.size() - 1] == ']') {
        return std::move(arg.second);
    }
    throw std::runtime_error(std::format("{}{}{}{}{}",
                                            "Invalid type: Expecting array. But parameter '",
                                            arg.first,
                                            "' has the value >",
                                            view,
                                            "<"));
}

Data::JSONObject ServerType::Tool::getObject(typename Data::MapJSONObject::value_type& arg) const
{
    std::string_view view = arg.second.getView();
    if (view.size() >= 2 && view[0] == '{' && view[view.size() - 1] == '}') {
        return std::move(arg.second);
    }
    throw std::runtime_error(std::format("{}{}{}{}{}",
                                            "Invalid type: Expecting object. But parameter '",
                                            arg.first,
                                            "' has the value >",
                                            view,
                                            "<"));
}

double ServerType::Tool::getNumber(typename Data::MapJSONObject::value_type& arg) const
{
    std::string_view view = arg.second.getView();
    double result;
    char const* viewStart = &view[0];
    char const* viewEnd   = &view[view.size()];
    auto [ptr, ec] = std::from_chars(viewStart, viewEnd, result);
    if (ec == std::errc() && ptr == viewEnd) {
        return result;
    }

    throw std::runtime_error(std::format("{}{}{}{}{}",
                                            "Invalid type: Expecting double. But parameter '",
                                            arg.first,
                                            "' has the value >",
                                            view,
                                            "<"));
}

void ServerType::Tool::extractParm(Data::PODValueMap& values, Data::OptMapJSONObject& optArguments) const
{
    if (optArguments.has_value()) {

        Data::MapJSONObject& arguments = optArguments.value();

        // Pull data from the input.
        for (auto& arg: arguments) {
            auto find = inputSchema.properties.find(arg.first);
            Data::Type argType = find == std::end(inputSchema.properties) ? Data::Type::String : find->second.type.value_or(Data::Type::String);
            switch (argType)
            {
                case Data::Type::String:    values.insert_or_assign(arg.first, getString(arg));     break;
                case Data::Type::Boolean:   values.insert_or_assign(arg.first, getBool(arg));       break;
                case Data::Type::Integer:   values.insert_or_assign(arg.first, getInt(arg));        break;
                case Data::Type::Number:    values.insert_or_assign(arg.first, getNumber(arg));     break;
                case Data::Type::Array:     values.insert_or_assign(arg.first, getArray(arg));      break;
                case Data::Type::Object:    values.insert_or_assign(arg.first, getObject(arg));     break;
                case Data::Type::Null:      values.insert_or_assign(arg.first, getNull(arg));       break;
            }
        }
    }

    // check required parameters.
    if (inputSchema.required.has_value()) {
        std::string missing;
        std::string sep;
        for (auto const& required: inputSchema.required.value()) {
            auto find = values.find(required);
            if (find == std::end(values)) {
                missing += sep + required;
                sep = ", ";
            }
        }
        if (!missing.empty()) {
            // TODO: missing required parameter.
            throw std::runtime_error("Missing parameter(s): "s + missing);
        }
    }

    // provide default values for properties that are not provided.
    for (auto const& property: inputSchema.properties) {
        auto find = values.find(property.first);
        if (find == std::end(values) && property.second.defaultValue.has_value()) {
            values.insert_or_assign(property.first, property.second.defaultValue.value());
        }
    }
}
