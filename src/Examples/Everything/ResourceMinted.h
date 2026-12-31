#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_RESOURCE_MINTED_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_RESOURCE_MINTED_H

#include "MintedData.h"

#include "NisseMCP/ServerTypeResource.h"
#include "NisseMCP/DataResource.h"
#include "NisseMCP/DataContent.h"

#include <string>
#include <string_view>
#include <map>
#include <list>
#include <chrono>

namespace MCP = ThorsAnvil::Nisse::MCP;


class ResourceMinted: public MCP::ServerType::Resource
{
    MintedData&     mintedData;
    public:
        ResourceMinted(MintedData& mintedData);
        virtual void getResource(MCP::ServerType::ResourceActionTransport& resourceTransport, MCP::MapString const&, MCP::Data::InputResponses const&) const override;
};

#endif
