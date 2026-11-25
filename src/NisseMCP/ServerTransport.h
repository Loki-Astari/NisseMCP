#ifndef THORSANVIL_NISSE_MCP_RESOURCE_READER_H
#define THORSANVIL_NISSE_MCP_RESOURCE_READER_H

#include "NisseMCPConfig.h"
#include "ActionTool.h"
#include "DataResource.h"
#include "Reactor.h"

#include <string>
#include <string_view>
#include <map>
#include <optional>
#include <ostream>
#include <sstream>

namespace ThorsAnvil::Nisse::MCP
{

class ServerResourceTransport
{
    public:
        virtual ~ServerResourceTransport()   {}
        std::ostream& getOutput(std::string_view uri, Data::ResourceContentType type);
        virtual std::ostream& getOutput(std::string_view uri, Data::ResourceContentType type, std::string_view mimeType)    = 0;
};

class SimpleServerResourceTransport: public ServerResourceTransport
{
    struct SimpleBlock
    {
        Data::ResourceContentType   type;
        std::stringstream           output;
        SimpleBlock(Data::ResourceContentType type)
            : type{type}
        {}
    };
    std::map<std::string, SimpleBlock>      streams;
    Data::TextBlobResourceContents          contents;
    public:
        using ServerResourceTransport::getOutput;
        virtual std::ostream& getOutput(std::string_view uri, Data::ResourceContentType type, std::string_view mimeType) override;
        Data::TextBlobResourceContents getContent() &&;
};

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

}

#endif
