#include "ServerTypeResource.h"
#if 0
#include "DataResource.h"

#include "ThorsCrypto/base64.h"

#include <algorithm>

using namespace ThorsAnvil::Nisse::MCP::ServerType;


// Just a convenience function for call the cirtual method.
std::ostream& ServerResourceTransport::getOutput(std::string_view uri, Data::ResourceContentType type)
{
    return getOutput(uri, type, Data::resourceContentTypeDefaultMimeType[type]);
}

std::ostream& SimpleServerResourceTransport::getOutput(std::string_view uri, Data::ResourceContentType type, std::string_view mimeType)
{
    contents.emplace_back(Data::TextBlobResourceContent{std::string{uri}, std::string{mimeType}, {}, {}, {}});
    auto value = streams.insert_or_assign(std::string{uri}, type);

    return value.first->second.output;
}

ThorsAnvil::Nisse::MCP::Data::TextBlobResourceContents SimpleServerResourceTransport::getContent() &&
{
    for (auto& c: contents) {
        auto find = streams.find(c.uri);
        if (find == std::end(streams)) {
            // TODO Error
            break;
        }
        if (find->second.type == Data::Text) {
            c.text = std::move(find->second.output).str();
        }
        else {
            auto view = find->second.output.view();
            std::string encoded;
            encoded.reserve(view.size() * 4 / 3 + 3);


            std::copy(ThorsAnvil::Crypto::make_encode64(std::begin(view)), ThorsAnvil::Crypto::make_encode64(std::end(view)),
                    std::back_inserter(encoded));
            c.blob = std::move(encoded);
        }
    }
    return std::move(contents);
}
#endif
