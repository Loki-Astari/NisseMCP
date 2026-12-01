#include "ResourceFile.h"
#include "ServerIcons.h"

#include <string>
#include <string_view>
#include <format>
#include <cctype>
#include <fstream>
#include <algorithm>

using namespace std::string_view_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/prompts/args.ts
ResourceFile::ResourceFile(std::string_view localFileName, std::string_view externalUri)
    : Resource(externalUri)
    , fileName{localFileName}
{
    name = localFileName;
    uri  = externalUri;
    description = std::format("Static document file exposed from /docs: {}", localFileName);
    mimeType = getMimeType(localFileName);
    icons = resourceIcons;
}

void ResourceFile::getResource(MCP::ServerType::ServerResourceTransport& resourceTransport, MCP::MapString const&) const
{
    std::ostream& output = resourceTransport.getOutput(uri.value(), MCP::Data::Text, mimeType.value());
    std::ifstream file{fileName};
    output << file.rdbuf();
}

bool ResourceFile::iendsWith(std::string_view localFileName, std::string_view suffix)
{
    if (localFileName.size() < suffix.size()) {
        return false;
    }
    std::string_view fileNameSuffix = localFileName.substr(localFileName.size() - suffix.size());
    return std::equal(std::begin(fileNameSuffix), std::end(fileNameSuffix), std::begin(suffix), [](auto a, auto b){return std::tolower(a) == std::tolower(b);});
}

std::string ResourceFile::getMimeType(std::string_view localFileName)
{
    if (iendsWith(localFileName, ".md"sv) || iendsWith(localFileName, ".markdown"sv)) {
        return "text/markdown";
    }

    if (iendsWith(localFileName, ".txt"sv)) {
        return "text/plain";
    }

    if (iendsWith(localFileName, ".json"sv)) {
        return "application/json";
    }

    return "text/plain";
}
