#ifndef THORSANVIL_NISSE_MCP_SERVER_H
#define THORSANVIL_NISSE_MCP_SERVER_H

#include "NisseMCPConfig.h"
#include "Common.h"
#include "JsonRPC.h"
#include "ThorSerialize/JsonThor.h"
#include "ThorSerialize/PrinterConfig.h"
#include <functional>
#include <map>

namespace ThorsAnvil::Nisse::MCP
{

using Action    = std::function<void(std::string const&, std::string_view)>;
using ActionMap = std::map<std::string, Action>;

struct ServerArgs
{
    Type        type = Type::Invalid;
    int         port;
};

class Server
{
    static ThorsAnvil::Serialize::PrinterConfig     outputConfig;
    ActionMap       actionMap;
    public:
        Server(ServerArgs const& args);
        void run();

        template<typename Request, typename Response>
        void addAction(std::string const& action, std::function<Response(Request&&)>&& func)
        {
            actionMap[action] = [func = std::move(func)](std::string const& id, std::string_view param)
            {
                Request    request;
                param >> ThorsAnvil::Serialize::jsonImporter(request);
                Response response = func(std::move(request));

                std::cout << ThorsAnvil::Serialize::jsonExporter(JsonRPCResponse<Response>{"2.0", id, response}, outputConfig) << "\n";
            };
        }
};
}

#endif
