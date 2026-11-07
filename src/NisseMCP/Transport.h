#ifndef THORSANVIL_NISSE_MCP_TRANSPORT_H
#define THORSANVIL_NISSE_MCP_TRANSPORT_H

#include "NisseMCPConfig.h"
#include "Common.h"
#include "JsonRPC.h"
#include "ThorSerialize/JsonThor.h"
#include "ThorSerialize/PrinterConfig.h"

#include <iostream>
#include <string>
#include <string_view>
#include <map>
#include <atomic>
#include <functional>
#include <utility>

namespace ThorsAnvil::Nisse::MCP
{

template<typename Response>
using ResponseCB    = std::function<void(Response const&)>;
using ResponseFunc  = std::function<void(std::string_view)>;
using ResponseMap   = std::map<long, ResponseFunc>;
using ActionFunc    = std::function<void(OptSerializableId const&, std::string_view)>;
using ActionMap     = std::map<std::string, ActionFunc>;

class Transport
{
    static ThorsAnvil::Serialize::PrinterConfig     outputConfig;
    static std::atomic<long>                        count;

    ResponseMap         responseMap;
    std::istream&       input;
    std::ostream&       output;

    // Each call returns a unique id, even when called from several threads at once.
    // Relaxed ordering is enough: we only need uniqueness, not ordering with other memory.
    static long getNextId()
    {
        return count.fetch_add(1, std::memory_order_relaxed) + 1;
    }

    public:
        Transport(std::istream& in, std::ostream& out)
            : input{in}
            , output{out}
        {}
        virtual ~Transport()    {}

        template<typename Action>
        long sendRequest(typename Action::Request const& request, ResponseCB<typename Action::ClientResponse>&& action)
        {
            using Request = typename Action::Request;
            using Resonse = typename Action::ClientResponse;

            long id = getNextId();
            responseMap[id] = [action = std::move(action)](std::string_view result)
            {
                Resonse        response;
                result >> ThorsAnvil::Serialize::jsonImporter(response);
                action(response);
            };
            output << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{id, Action::method, request}, outputConfig) << "\n";
            return id;
        }
        template<typename Action>
        void sendNotification(typename Action::Request const& request)
        {
            using Request  = typename Action::Request;
            output << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{Action::method, request}, outputConfig) << "\n";
        }
        template<typename Action>
        void sendResponse(SerializableId id, typename Action::Response const& response)
        {
            using Response = typename Action::Response;
            output << ThorsAnvil::Serialize::jsonExporter(JsonRPCResponse<Response const>{std::move(id), response}, outputConfig) << "\n";
        }
        template<typename ErrorData>
        void sendError(SerializableId id, int code, std::string_view message, ErrorData data)
        {
            output << ThorsAnvil::Serialize::jsonExporter(JsonRPCError<ErrorData>{id, code, message, std::move(data)}, outputConfig) << "\n";
        }

        bool getRequestOrNotification(JsonRPCInput& request);
};

}

#endif
