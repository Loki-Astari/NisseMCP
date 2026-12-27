#ifndef THORSANVIL_NISSE_MCP_DATA_COMMON_H
#define THORSANVIL_NISSE_MCP_DATA_COMMON_H

#include "NisseMCPConfig.h"
#include "Common.h"
#include "SerializableId.h"
#include "RangeLink.h"
#include "MapPODValue.h"

#include "ThorSerialize/Traits.h"
#include "ThorsCrypto/base64.h"

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <utility>
#include <algorithm>
#include <iterator>
#include <type_traits>
#include <ranges>

namespace ThorsAnvil::Nisse::MCP::Data
{

// https://modelcontextprotocol.io/specification/2026-07-28/schema#resulttype
enum class ResultType {complete, input_required}; // TODO Any other string
// https://modelcontextprotocol.io/specification/
// There is no specific definition of CacheScope. But I have only seen public/private as the values accepted.
enum class CacheScope {Public, Private};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#role
enum class Role {user, assistant};
using Roles = std::vector<Role>;
using OptRoles = std::optional<Roles>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#icon-theme
enum class Theme {light, dark};
using OptTheme = std::optional<Theme>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#logginglevel
enum class LoggingLevel {debug, info, notice, warning, error, critical, alert, emergency};
using OptLoggingLevel = std::optional<LoggingLevel>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#progresstoken
using ProgressToken = SerializableId;
using OptProgressToken = OptSerializableId;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#requestid
using RequestId = SerializableId;
using OptRequestId = OptSerializableId;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#metaobject
// TODO: Not really a map
using MetaObject = std::map<std::string, std::string>;
using OptMetaObject = std::optional<MetaObject>;

using ArgumentValues = std::map<std::string, std::string>;
using OptArgumentValues = std::optional<ArgumentValues>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#icon
struct Icon
{
    std::string                 src;
    OptString                   mimeType;
    OptStrings                  sizes;
    OptTheme                    theme;
};
using Icons = std::vector<Icon>;
using OptIcons = std::optional<Icons>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#implementation
struct Implementation
{
    OptIcons                    icons;
    std::string                 name;
    OptString                   title;
    std::string                 version;
    OptString                   description;
    OptString                   websiteUrl;
};
using OptImplementation = std::optional<Implementation>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#resultmetaobject
struct ResultMetaObject
{
    Implementation              serverInfo;
    //  TODO [key: string]: unknown;
};
using CRefResultMetaObject = CRef<ResultMetaObject>;
using OptCRefResultMetaObject = std::optional<CRefResultMetaObject>;
using OptResultMetaObject = std::optional<ResultMetaObject>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#clientcapabilities
using Roots = std::map<std::string, JSONObject>;
using OptRoots = std::optional<Roots>;

struct Sampling
{
    OptJSONObject               context;
    OptJSONObject               tools;
};
using OptSampling = std::optional<Sampling>;

struct Elicitation
{
    OptJSONObject               form;
    OptJSONObject               url;
};
using OptElicitation = std::optional<Elicitation>;

struct ClientCapabilities
{
    // TODO
    OptMapJSONObject            experimental;       // experimental?    { [key: string]: JSONObject };
    OptRoots                    roots;              // roots?           {};
    OptSampling                 sampling;           // sampling?        { context?: JSONObject; tools?: JSONObject };
    OptElicitation              elicitation;        // elicitation?     { form?: JSONObject; url?: JSONObject };
    OptMapJSONObject            extensions;         // extensions?      { [key: string]: JSONObject };

    // Note: ClientCapabilities should not be interpreted strictly.
    //       Need a feature in Serializer to indicate that anything is allowed.
    //       The following fields are added by "MCP Inspector Web"
    //       TODO: New feature for Serializer.
    OptMapJSONObject            tasks;              // tasks?           { [key: string]: JSONObject };
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#requestmetaobject
struct RequestMetaObject
{
    OptProgressToken            progressToken;
    Version                     protocolVersion     = Version::v2026_07_28;
    OptImplementation           clientInfo;
    ClientCapabilities          clientCapabilities;
    OptLoggingLevel             logLevel;
    // TODO [key: string]: unknown;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#paginatedrequestparams
struct PaginatedRequestParams
{
    RequestMetaObject   _meta;
    OptString           cursor;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#annotations
struct Annotations
{
    OptRoles            audience;
    OptLong             priority;
    OptString           lastModified;
};
using OptAnnotations = std::optional<Annotations>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#inputresponses
enum Action {Accept, Decline, Cancel};
struct InputResponseRequest
{
    Action              action;
    OptMapPODValue      content;
};
using InputResponses = std::map<std::string, InputResponseRequest>;
using OptInputResponses = std::optional<InputResponses>;

template<typename T>
struct IsTextRange: std::bool_constant<std::is_same_v<std::decay_t<T>, char>>
{};
using RangeText = RangeLink<IsTextRange>;
using OptRangeText = std::optional<RangeText>;

// TextBlobResourceContent is an amalgamation of these two types.
// https://modelcontextprotocol.io/specification/2026-07-28/schema#blobresourcecontents
// https://modelcontextprotocol.io/specification/2026-07-28/schema#textresourcecontents
enum ResourceContentType {Text, Blob};

/*
 * A range adapter that base64 encodes the chars of the underlying range.
 * The underlying range is owned by the view, so it can be safely
 * copied into a RangeLink. Each call to begin() starts a new encoding pass.
 *
 * Note: R only needs to be an input_range, so a single pass range
 *       (e.g. std::ranges::subrange<std::istreambuf_iterator<char>>) can be used.
 *       For these each call to begin() continues from where the last pass
 *       stopped, so the view can only be serialized once.
 */
template<std::ranges::input_range R>
requires std::ranges::common_range<R const>
class Base64EncodeView
{
    R       data;
    public:
        Base64EncodeView(R data)
            : data(std::move(data))
        {}
        auto begin() const  {return ThorsAnvil::Crypto::make_encode64(std::ranges::begin(data));}
        auto end()   const  {return ThorsAnvil::Crypto::make_encode64(std::ranges::end(data));}
};

/*
 * The output version of TextBlobResourceContent (see below).
 * The text/blob is any range of char (copied into a RangeLink) so the
 * content does not need to be materialized into a std::string.
 */
struct TextBlobResourceContentRange
{
    std::string         uri;
    OptString           mimeType;
    OptMetaObject       _meta;
    //
    // A resource should have one of these two.
    // No automated way of enforcing this currently.
    // Need to explicitly code this (assuming we want to check)
    OptRangeText        text;
    OptRangeText        blob;

    public:
        TextBlobResourceContentRange()                                           {}

        template<std::ranges::range R>
        TextBlobResourceContentRange(Data::ResourceContentType type, std::string uri, OptString const& mimeType, R data)
            : uri{std::move(uri)}
            , mimeType{mimeType}
        {
            init(type, std::move(data));
        }
        template<std::ranges::range R>
        TextBlobResourceContentRange(Data::ResourceContentType type, std::string uri, R data)
            : TextBlobResourceContentRange(type, std::move(uri), getDefaultMimeType(type), std::move(data))
        {}
        // Non range data (e.g. string literals) is converted to std::string so the RangeLink owns a copy.
        TextBlobResourceContentRange(Data::ResourceContentType type, std::string uri, OptString const& mimeType, std::string data)
            : uri{std::move(uri)}
            , mimeType{mimeType}
        {
            init(type, std::move(data));
        }
        TextBlobResourceContentRange(Data::ResourceContentType type, std::string uri, std::string data)
            : TextBlobResourceContentRange(type, std::move(uri), getDefaultMimeType(type), std::move(data))
        {}

    private:
        template<std::ranges::range R>
        void init(Data::ResourceContentType type, R data)
        {
            switch (type)
            {
                case Data::ResourceContentType::Text:
                    text.emplace(std::move(data));
                    break;
                case Data::ResourceContentType::Blob:
                    if (mimeType == "application/octet-stream") {
                        blob.emplace(Base64EncodeView<R>{std::move(data)});
                    }
                    else {
                        blob.emplace(std::move(data));
                    }
                    break;
            }
        }
        static std::string const& getDefaultMimeType(Data::ResourceContentType type)
        {
            static const std::string defaultMimeType[2] = {"text/plain", "application/octet-stream"};
            return defaultMimeType[type];
        }
};
struct TextBlobResourceContent
{
    std::string         uri;
    OptString           mimeType;
    OptMetaObject       _meta;
    //
    // A resource should have one of these two.
    // No automated way of enforcing this currently.
    // Need to explicitly code this (assuming we want to check)
    OptString           text;
    OptString           blob;

    public:
        TextBlobResourceContent()                                           {}
        TextBlobResourceContent(TextBlobResourceContent const&)             = default;
        TextBlobResourceContent(TextBlobResourceContent&&)                  = default;
        TextBlobResourceContent& operator=(TextBlobResourceContent const&)  = default;
        TextBlobResourceContent& operator=(TextBlobResourceContent&&)       = default;
        TextBlobResourceContent(Data::ResourceContentType type, std::string uri, OptString const& mimeType, std::string&& data)
            : uri{std::move(uri)}
            , mimeType{mimeType}
        {
            switch (type)
            {
                case Data::ResourceContentType::Text:
                    text = std::move(data);
                    break;
                case Data::ResourceContentType::Blob:
                    if (mimeType == "application/octet-stream") {
                        std::string encoded;
                        encoded.reserve(data.size() * 4 / 3 + 3);
                        std::copy(ThorsAnvil::Crypto::make_encode64(std::begin(data)), ThorsAnvil::Crypto::make_encode64(std::end(data)),
                              std::back_inserter(encoded));
                        blob = std::move(encoded);
                    }
                    else {
                        blob = std::move(data);
                    }
                    break;
            }
        }
        TextBlobResourceContent(Data::ResourceContentType type, std::string uri, std::string&& data)
            : TextBlobResourceContent(type, uri, getDefaultMimeType(type), std::forward<std::string>(data))
        {}

    private:
        std::string const& getDefaultMimeType(Data::ResourceContentType type)
        {
            static const std::string defaultMimeType[2] = {"text/plain", "application/octet-stream"};
            return defaultMimeType[type];
        }
};
using TextBlobResourceContents = std::vector<TextBlobResourceContent>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#notificationmetaobject
struct NotificationMetaObject
{
    OptRequestId   subscriptionId;
    // TODO [key: string]: unknown;
};
using OptNotificationMetaObject = std::optional<NotificationMetaObject>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#notificationparams
struct NotificationParams
{
    OptNotificationMetaObject     _meta;
};

}

ThorsAnvil_MakeEnumAlt(ThorsAnvil::Nisse::MCP::Data::CacheScope,                "public", "private");

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::Icon,                        src, mimeType, sizes, theme);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::Implementation,              icons, name, title, version, description, websiteUrl);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::Sampling,                    context, tools);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::Elicitation,                 form, url);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ClientCapabilities,          experimental, roots, sampling, elicitation, extensions, tasks);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::RequestMetaObject,           progressToken, protocolVersion, clientInfo, clientCapabilities, logLevel);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::PaginatedRequestParams,      _meta, cursor);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ResultMetaObject,            serverInfo);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::Annotations,                 audience, priority, lastModified);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::InputResponseRequest,        action, content);
ThorsAnvil_MakeTrait(ThorsAnvil ::Nisse::MCP::Data::TextBlobResourceContent,    uri, mimeType, text, blob, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::TextBlobResourceContentRange,uri, mimeType, text, blob, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::NotificationMetaObject,      subscriptionId);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::NotificationParams,          _meta);

ThorsAnvil_MakeEnumAlt(ThorsAnvil::Nisse::MCP::Data::Action,                    "accept", "decline", "cancel");

ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Data::RequestMetaObject,        {"protocolVersion", "io.modelcontextprotocol/protocolVersion"}, {"clientInfo", "io.modelcontextprotocol/clientInfo"}, {"clientCapabilities", "io.modelcontextprotocol/clientCapabilities"}, {"logLevel", "io.modelcontextprotocol/logLevel"});
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Data::ResultMetaObject,         {"serverInfo", "io.modelcontextprotocol/serverInfo"});
ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Data::NotificationMetaObject,   {"subscriptionId", "io.modelcontextprotocol/subscriptionId"});

#endif
