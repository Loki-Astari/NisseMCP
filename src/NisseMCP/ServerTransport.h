#ifndef THORSANVIL_NISSE_MCP_RESOURCE_READER_H
#define THORSANVIL_NISSE_MCP_RESOURCE_READER_H

#include "NisseMCPConfig.h"
#include "ActionTool.h"
#include "DataResource.h"
#include "Reactor.h"

#include <sstream>
#include <string_view>
#include <string>
#include <map>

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
    ActionTransport<Action::ToolCall>&    transport;
    Data::ContentBlocks                 content;
    public:
        ServerToolTransport(ActionTransport<Action::ToolCall>& transport)
            : transport{transport}
        {}
        bool isOk() const {return !transport.hasReplied();}
        Data::ContentBlocks getContent() &&
        {
            return std::move(content);
        }

        void sendContent(Data::ContentBlock&& data)
        {
            content.emplace_back(std::move(data));
        }

        template<typename T>
        void sendStructuredData(T&& data)
        {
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
