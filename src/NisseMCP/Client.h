#ifndef THORSANVIL_NISSE_MCP_CLIENT_H
#define THORSANVIL_NISSE_MCP_CLIENT_H

#include "NisseMCPConfig.h"
#include "Common.h"
#include <string_view>
#include <functional>

namespace ThorsAnvil::Nisse::MCP
{

struct ClientArgs
{
    Type                type = Type::Invalid;
    std::string_view    appPath;
    std::string_view    host;
    int                 port;
    std::string_view    token;
};

class Client
{
    public:
        Client(ClientArgs const& args);

        template<typename Request>
        void send(Request const& request, std::function<void(typename Request::Response)>&& cb)
        {
            ((void)request);
            using Response = typename Request::Response;
            cb(Response{});
        }
};

}

#endif
