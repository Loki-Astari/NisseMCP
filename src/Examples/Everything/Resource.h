#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_RESOURCE_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_RESOURCE_H

#include "NisseMCP/DataCommon.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

struct URL
{
    std::string  url;
    URL(std::string_view url)
        : url{url}
    {}
    std::string const& toString()   {return url;}
};

URL textResourceUri(int resourceId);
URL blobResourceUri(int resourceId);

MCP::Data::TextBlobResourceContent textResource(URL uri, int resourceId);
MCP::Data::TextBlobResourceContent blobResource(URL uri, int resourceId);

#endif
