#include "ResourceReader.h"
#include "JsonCommon.h"

using namespace ThorsAnvil::Nisse::MCP;


// Just a convenience function for call the cirtual method.
std::ostream& ResourceReader::getOutput(std::string_view uri, Json::ResourceContentType type)
{
    return getOutput(uri, type, Json::resourceContentTypeDefaultMimeType[type]);
}

std::ostream& SimpleResourceReader::getOutput(std::string_view uri, Json::ResourceContentType type, std::string_view mimeType)
{
    contents.emplace_back(Json::TextBlobResourceContent{std::string{uri}, std::string{mimeType}, {}, {}, {}});
    auto value = streams.insert_or_assign(std::string{uri}, type);

    return value.first->second.output;
}

Json::TextBlobResourceContents SimpleResourceReader::getContent() &&
{
    for (auto& c: contents) {
        auto find = streams.find(c.uri);
        if (find == std::end(streams)) {
            // TODO Error
            break;
        }
        if (find->second.type == Json::Text) {
            c.text = std::move(find->second.output).str();
        }
        else {
            c.blob = std::move(find->second.output).str();
        }
    }
    return std::move(contents);
}
