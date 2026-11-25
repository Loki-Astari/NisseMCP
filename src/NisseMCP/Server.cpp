#include "Server.h"
#include "ActionPrompt.h"
#include "ActionDiscovery.h"
#include "ActionResource.h"
#include "ActionTool.h"
#include "DataCommon.h"
#include "JsonRPC.h"
#include "PODValue.h"
#include "ThorSerialize/JsonThor.h"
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

std::optional<Data::CapabilityResource> Server::buildCapabilityResource(std::vector<ServerType::Resource*> const& resources, std::vector<ServerType::Resource*> const& templateResources, bool updateNotify)
{
    auto result = buildCapability<Data::CapabilityResource>(resources, updateNotify);
    if (result.has_value()) {
        return result;
    }
    return buildCapability<Data::CapabilityResource>(templateResources, updateNotify);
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
                .resources = buildCapabilityResource(resources, resTemplates, args.resourceUpdateNotify)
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
        auto find = std::find_if(std::begin(tools), std::end(tools), [&param](auto const& tool){return param.name == tool->name;});
        if (find == std::end(tools)) {
            throw MCP::MCPInvalidParam{"Tool not found"sv, LogInfoInternal{"me", param.name}};
        }

        ServerType::Tool&           tool = *(*find);
        ServerToolTransport         toolTransport{transport};
        Data::PODValueMap           alternativeValues;
        Data::PODValueMap&          values = param.arguments.has_value() ? param.arguments.value() : alternativeValues;
        try
        {
            if (tool.validateArguments(toolTransport, values)) {
                tool.call(toolTransport, values);
            }
        }
        catch (ErrorOut<LogInfoInternal> const&)    {throw;}
        catch (std::exception const& e) {toolTransport.sendContent(Data::TextContent{.text = std::format("Tool Exception: {}", e.what())}, true);}
        catch (...)                     {toolTransport.sendContent(Data::TextContent{.text = "Tool Exception: Unknown"}, true);}

        if (!toolTransport.replyAreadySent())
        {
            transport.sendResponse(Data::CallToolResult<std::optional<int>>
            {
                ._meta              = {},
                .resultType         = Data::ResultType::complete,
                .content            = std::move(toolTransport).getContent(),
                .structuredContent  = {},
                .isError            = toolTransport.hasError(),
            });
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

bool ServerType::Tool::validateType(ServerToolTransport& toolTransport, std::string const& argumentName, Data::PODValue const& argumentValue, Data::Property const& property) const
{
    Data::PODType   argumentType  = argumentValue.getType();
    if (property.type.has_value())
    {
        // Input argument found. Check that it is the correct type.
        if (argumentType != property.type.value()) {
            toolTransport.sendContent(Data::TextContent{.text = std::format("Error: Invalid Type. Input argument {} type {} but expected {}", argumentName, Data::to_string_view(argumentType), Data::to_string_view(property.type.value()))}, true);
            return false;
        }
    }
    else if (property.anyOf.has_value())
    {
        bool ok = false;
        for (auto const& sub: property.anyOf.value()) {
            if (argumentType == sub.type) {
                ok = true;
                break;
            }
        }
        if (!ok) {
            std::string sep;
            std::stringstream expectedTypes;
            for (auto const& sub: property.anyOf.value()) {
                expectedTypes << sep << Data::to_string_view(sub.type);
                sep = ", ";
            }

            toolTransport.sendContent(Data::TextContent{.text = std::format("Error: Invalid Type. Input argument {} type {} but expected any of {}", argumentName,  Data::to_string_view(argumentType), expectedTypes.str())}, true);
            return false;
        }
    }
    return true;
}
bool ServerType::Tool::validateNull(ServerToolTransport& /*toolTransport*/, std::string const& /*argumentName*/, Data::Property const& /*property*/) const
{
    return true;
}

bool ServerType::Tool::validateBool(ServerToolTransport& /*toolTransport*/, std::string const& /*argumentName*/, bool const& /*value*/, Data::Property const& /*property*/) const
{
    return true;
}

bool ServerType::Tool::validateString(ServerToolTransport& toolTransport, std::string const& argumentName, std::string const& value, Data::Property const& property) const
{
    if (property.enumValue.has_value()) {
        auto find = std::find(std::begin(property.enumValue.value()), std::end(property.enumValue.value()), value);
        if (find == std::end(property.enumValue.value())) {
            std::stringstream message;
            std::string sep;
            for (auto const& enumItem: property.enumValue.value()) {
                message << sep << enumItem;
                sep = ", ";
            }
            toolTransport.sendContent(Data::TextContent{.text = std::format("Error: Bad Enum. Input argument {} enum value expected >{}< got >{}<", argumentName, message.str(), value)}, true);
            return false;
        }
        return true;
    }
    bool ok = true;
    if (property.maxLength.has_value()) {
        if (value.size() > static_cast<std::size_t>(property.maxLength.value())) {
            toolTransport.sendContent(Data::TextContent{.text = std::format("Error: Bad Length. Input argument {} exceeds maxLength {} with a length of {}", argumentName, property.maxLength.value(), value.size())}, true);
            ok = false;
        }
    }
    if (property.format.has_value()) {
        switch (property.format.value())
        {
            case Data::StringFormat::None:  break;
            case Data::StringFormat::Uri:   ok = validateURI(toolTransport, argumentName, value) && ok;break;
        }
    }
    return ok;

#if 0
    // TODO
    OptStrings              enumNames;          // This is a display values for the enumValues field.
#endif
}

bool ServerType::Tool::validateURI(ServerToolTransport& toolTransport, std::string const& argumentName, std::string const& value) const
{
    auto find = value.find("://");
    if (find == std::string::npos || find+3 == value.size()) {
        toolTransport.sendContent(Data::TextContent{.text = std::format("Error: Invalid Format URI. Input argument {} does not have expected format of URI >{}<", argumentName, value)}, true);
        return false;
    }
    return true;
}

bool ServerType::Tool::validateInteger(ServerToolTransport& toolTransport, std::string const& argumentName, long const& value, Data::Property const& property) const
{
    bool ok = true;
    if (property.minimum.has_value() && (value < property.minimum.value())) {
        toolTransport.sendContent(Data::TextContent{.text = std::format("Error: Bad Range. Input argument {} below minimum {} with >{}<", argumentName, property.minimum.value(), value)}, true);
        ok = false;
    }
    if (property.maximum.has_value() && (value > property.maximum.value())) {
        toolTransport.sendContent(Data::TextContent{.text = std::format("Error: Bad Range. Input argument {} above maximum {} with >{}<", argumentName, property.maximum.value(), value)}, true);
        ok = false;
    }
    return ok;
}

bool ServerType::Tool::validateNumber(ServerToolTransport& toolTransport, std::string const& argumentName, double const& value, Data::Property const& property) const
{
    bool ok = true;
    if (property.minimum.has_value() && (value < property.minimum.value())) {
        toolTransport.sendContent(Data::TextContent{.text = std::format("Error: Bad Range. Input argument {} below minimum {} with >{}<", argumentName, property.minimum.value(), value)}, true);
        ok = false;
    }
    if (property.maximum.has_value() && (value > property.maximum.value())) {
        toolTransport.sendContent(Data::TextContent{.text = std::format("Error: Bad Range. Input argument {} above maximum {} with >{}<", argumentName, property.maximum.value(), value)}, true);
        ok = false;
    }
    return ok;
}

bool ServerType::Tool::validateObject(ServerToolTransport& /*toolTransport*/, std::string const& /*argumentName*/, Data::JSONObject const& /*value*/, Data::Property const& /*property*/) const
{
    // TODO
    return true;
}

bool ServerType::Tool::validateArray(ServerToolTransport& /*toolTransport*/, std::string const& /*argumentName*/, Data::JSONObject const& /*value*/, Data::Property const& /*property*/) const
{
#if 0
    // TODO
    OptSubProperty          items;              // When type is Array
#endif
    return true;
}

// void ServerType::Tool::extractParm(Data::PODValueMap& values, Data::OptMapJSONObject& optArguments) const
bool ServerType::Tool::validateArguments(ServerToolTransport& toolTransport, Data::PODValueMap& values) const
{
    bool ok = true;

    // check required parameters.
    if (inputSchema.required.has_value()) {
        for (auto const& required: inputSchema.required.value()) {
            auto find = values.find(required);
            if (find == std::end(values)) {
                toolTransport.sendContent(Data::TextContent{.text = std::format("Error: Missing required parameter {}", required)}, true);
                ok = false;
            }
        }
    }

    // provide default values for properties that are not provided.
    for (auto const& property: inputSchema.properties) {
        auto find = values.find(property.first);
        if (find == std::end(values))
        {
            // No value in the arguments from the client.
            // But the input schema has a default value.
            if (property.second.defaultValue.has_value()) {
                values.insert_or_assign(property.first, Data::PODValue{property.second.defaultValue.value()});
            }
        }
        else
        {
            auto const&     argumentName  = find->first;
            Data::PODValue& argumentValue = find->second;

            if (!validateType(toolTransport, argumentName, argumentValue, property.second)) {
                ok = false;
                continue;
            }

            switch (argumentValue.getType())
            {
                case Data::PODType::Null:       ok = validateNull(toolTransport, argumentName, property.second)                                         && ok;break;
                case Data::PODType::Boolean:    ok = validateBool(toolTransport, argumentName, argumentValue.getData<bool>(), property.second)          && ok;break;
                case Data::PODType::String:     ok = validateString(toolTransport, argumentName, argumentValue.getData<std::string>(), property.second) && ok;break;
                case Data::PODType::Integer:    ok = validateInteger(toolTransport, argumentName, argumentValue.getData<long>(), property.second)       && ok;break;
                case Data::PODType::Number:     ok = validateNumber(toolTransport, argumentName, argumentValue.getData<double>(), property.second)      && ok;break;
                case Data::PODType::Object:     ok = validateObject(toolTransport, argumentName, argumentValue.getData<Data::JSONObject>(), property.second) && ok;break;
                case Data::PODType::Array:      ok = validateArray(toolTransport, argumentName, argumentValue.getData<Data::JSONObject>(), property.second)  && ok;break;
            }
#if 0
    // TODO ??
    OptValueOptions         oneOf;
#endif
        }
    }
    return ok;
}
