#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_RESOURCE_FILE_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_RESOURCE_FILE_H

#include "NisseMCP/Server.h"
namespace MCP = ThorsAnvil::Nisse::MCP;

class ResourceFile: public MCP::ServerType::Resource
{
    std::string fileName;
    public:
        ResourceFile(std::string_view localFileName, std::string_view uri);
        virtual void getResource(MCP::ServerResourceTransport& resourceTransport, MCP::TemplateValueMap const&) const override;

    private:
        static bool iendsWith(std::string_view localFileName, std::string_view suffix);
        static std::string getMimeType(std::string_view localFileName);
};

#endif
