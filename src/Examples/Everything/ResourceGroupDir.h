#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_RESOURCE_GROUP_DIR_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_RESOURCE_GROUP_DIR_H

#include "ResourceFile.h"
#include "NisseMCP/Server.h"

#include <string>
#include <string_view>
#include <map>

namespace MCP = ThorsAnvil::Nisse::MCP;

class ResourceGroupDir
{
    std::string dirName;
    std::string uriBase;
    std::map<std::string, ResourceFile>     resources;
    public:
        ResourceGroupDir(std::string_view dirName, std::string_view uriBase);

        void addResource(MCP::Server& server);
};

#endif
