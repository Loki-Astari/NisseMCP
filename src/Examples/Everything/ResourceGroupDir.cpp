#include "ResourceGroupDir.h"

#include <format>
#include <filesystem>

ResourceGroupDir::ResourceGroupDir(std::string_view dirNameParam, std::string_view uriBaseParam)
    : dirName{dirNameParam}
    , uriBase{uriBaseParam}
{
    // resources
    std::filesystem::path       dir{dirName};
    for (auto const& file: std::filesystem::directory_iterator{dir}) {
        auto const& name = file.path().filename().string();
        std::string uri = std::format("{}/{}", uriBase, name);
        std::string path = std::format("{}/{}", dirName, name);
        resources.try_emplace(uri, dirNameParam, name, uri);
    }
}

void ResourceGroupDir::addResource(MCP::Server& server)
{
    for (auto& resource: resources) {
        server.addResource(resource.second);
    }
}
