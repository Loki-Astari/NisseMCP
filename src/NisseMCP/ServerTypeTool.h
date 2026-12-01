#ifndef THORSANVIL_NISSE_MCP_TOOL_INTERFACE_H
#define THORSANVIL_NISSE_MCP_TOOL_INTERFACE_H

#include "NisseMCPConfig.h"
#include "ActionTool.h"
#include "Reactor.h"

#include <string>

namespace ThorsAnvil::Nisse::MCP::ServerType
{
class ServerToolTransport
{
    ActionTransport<Action::ToolCall>&      transport;
    Data::ContentBlocks                     content;
    bool                                    isError;
    public:
        ServerToolTransport(ActionTransport<Action::ToolCall>& transport)
            : transport{transport}
            , isError{false}
        {}
        bool replyAreadySent()          const {return transport.hasReplied();}
        std::optional<bool> hasError()  const {return isError ? std::optional<bool>{true} : std::optional<bool>{};}
        Data::ContentBlocks getContent() &&
        {
            return std::move(content);
        }

        void sendContent(Data::ContentBlock&& data, bool error = false)
        {
            if (!error && isError) {
                // Ignore good content if we have error messages.
                return;
            }
            // If we are adding errors (then clear all good input first).
            // We are either going to send error messages or results not both.
            if (error && !isError) {
                content.clear();
            }
            content.emplace_back(std::move(data));
            isError = isError || error;
        }

        template<typename T>
        void sendStructuredData(T&& data)
        {
            if (isError) {
                // Not going to send structured data if there is an error.
                return;
            }
            static const ThorsAnvil::Serialize::PrinterConfig config{ThorsAnvil::Serialize::OutputType::Stream};

            std::stringstream  content;
            content << ThorsAnvil::Serialize::jsonExporter(data, config);

            transport.sendResponse(Data::CallToolResult<T>
            {
                ._meta              = {},
                .resultType         = Data::ResultType::complete,
                .content            = {Data::TextContent{std::move(content).str(), {}, {}}},
                .structuredContent  = std::move(data),
                .isError            = {}
            });
        }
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
}
#endif
