#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_RESOURCE_MINTED_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_RESOURCE_MINTED_H

#include "NisseMCP/Server.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

class ResourceMinted: public MCP::ServerType::Resource
{
    public:
        ResourceMinted();
        virtual void getResource(MCP::ResourceReader& reader, MCP::TemplateValueMap const& val) override;
};

#endif
