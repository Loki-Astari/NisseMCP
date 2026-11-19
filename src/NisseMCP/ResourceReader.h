#ifndef THORSANVIL_NISSE_MCP_RESOURCE_READER_H
#define THORSANVIL_NISSE_MCP_RESOURCE_READER_H

#include "JsonResource.h"

#include <sstream>
#include <string_view>
#include <string>
#include <map>

namespace ThorsAnvil::Nisse::MCP
{

class ResourceReader
{
    public:
        virtual ~ResourceReader()   {}
        std::ostream& getOutput(std::string_view uri, Json::ResourceContentType type);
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
        using ResourceReader::getOutput;
        virtual std::ostream& getOutput(std::string_view uri, Json::ResourceContentType type, std::string_view mimeType) override;
        Json::TextBlobResourceContents getContent() &&;
};

}

#endif
