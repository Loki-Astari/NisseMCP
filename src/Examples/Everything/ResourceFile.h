#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_RESOURCE_FILE_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_RESOURCE_FILE_H

#include "NisseMCP/ServerTypeResource.h"

#include <string>
#include <string_view>

namespace MCP = ThorsAnvil::Nisse::MCP;

class ResourceFile: public MCP::ServerType::Resource
{
    std::string fileName;
    public:
        ResourceFile(std::string_view directory, std::string_view localFileName, std::string_view uri);
        virtual void getResource(MCP::ServerType::ResourceActionTransport& resourceTransport, MCP::MapString const&, MCP::Data::InputResponses const&) const override;

    private:
        static bool iendsWith(std::string_view localFileName, std::string_view suffix);
        static std::string getMimeType(std::string_view localFileName);
};

#endif
