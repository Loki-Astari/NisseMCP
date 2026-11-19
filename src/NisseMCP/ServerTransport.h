#ifndef THORSANVIL_NISSE_MCP_RESOURCE_READER_H
#define THORSANVIL_NISSE_MCP_RESOURCE_READER_H

#include "JsonResource.h"
#include "JsonTool.h"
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
        std::ostream& getOutput(std::string_view uri, Json::ResourceContentType type);
        virtual std::ostream& getOutput(std::string_view uri, Json::ResourceContentType type, std::string_view mimeType)    = 0;
};

class SimpleServerResourceTransport: public ServerResourceTransport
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
        using ServerResourceTransport::getOutput;
        virtual std::ostream& getOutput(std::string_view uri, Json::ResourceContentType type, std::string_view mimeType) override;
        Json::TextBlobResourceContents getContent() &&;
};

class ServerToolTransport
{
    ActionTransport<Json::ToolCall>&    transport;
    Json::ContentBlocks                 content;
    public:
        ServerToolTransport(ActionTransport<Json::ToolCall>& transport)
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
            static const ThorsAnvil::Serialize::PrinterConfig config{ThorsAnvil::Serialize::OutputType::Stream};

            std::stringstream  content;
            content << ThorsAnvil::Serialize::jsonExporter(data, config);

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

}

#endif
