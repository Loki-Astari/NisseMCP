#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_RESOURCE_RESOURCE_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_RESOURCE_RESOURCE_H

#include "NisseMCP/ServerTypeResource.h"

#include <string>
#include <string_view>

namespace MCP = ThorsAnvil::Nisse::MCP;

class ResourceText: public MCP::ServerType::Resource
{
    public:
        ResourceText(std::string_view uri);
        virtual void getResource(MCP::ServerType::ResourceActionTransport& resourceTransport, MCP::MapString const&, MCP::Data::InputResponses const&) const override;
};
class ResourceBlob: public MCP::ServerType::Resource
{
    public:
        ResourceBlob(std::string_view uri);
        virtual void getResource(MCP::ServerType::ResourceActionTransport& resourceTransport, MCP::MapString const&, MCP::Data::InputResponses const&) const override;
};

#endif
