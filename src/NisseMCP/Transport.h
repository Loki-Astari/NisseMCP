#ifndef THORSANVIL_NISSE_MCP_TRANSPORT_H
#define THORSANVIL_NISSE_MCP_TRANSPORT_H

#include "NisseMCPConfig.h"
#include "Common.h"
#include "JsonRPC.h"
#include "ThorSerialize/JsonThor.h"
#include "ThorSerialize/ParserConfig.h"
#include "ThorSerialize/PrinterConfig.h"
#include "ThorSerialize/Traits.h"
#include "ThorSerialize/Logging.h"

#include <iostream>
#include <string>
#include <string_view>
#include <map>
#include <atomic>
#include <functional>
#include <utility>
#include <chrono>

namespace ThorsAnvil::Nisse::MCP
{

template<typename Response>
using ResponseCB    = std::function<void(Response const&)>;
using ResponseFunc  = std::function<void(std::string_view)>;
using ResponseMap   = std::map<long, ResponseFunc>;
using ActionFunc    = std::function<void(OptSerializableId const&, std::string_view)>;
using ErrorAction   = std::function<void(SerializableId const&, int)>;
using ActionMap     = std::map<std::string, ActionFunc>;

struct LogInfo
{
    std::string     user;
    long            timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
    public:
        LogInfo(std::string_view user)
            : user{user}
        {}
};
struct LogInfoInternal: public LogInfo
{
    std::string_view    input;
    public:
        LogInfoInternal(std::string_view user, std::string_view input)
            : LogInfo{user}
            , input{input}
        {}
};

}
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::LogInfo,           user, timestamp);
ThorsAnvil_ExpandTrait(ThorsAnvil::Nisse::MCP::LogInfo, ThorsAnvil::Nisse::MCP::LogInfoInternal, input);

namespace ThorsAnvil::Nisse::MCP
{
class Transport
{
    static ThorsAnvil::Serialize::PrinterConfig     outputConfig;
    static ThorsAnvil::Serialize::ParserConfig      inputConfig;

    static std::atomic<long>                        count;

    ResponseMap         responseMap;
    std::istream&       input;
    std::ostream&       output;
    ErrorAction         errorCB;

    // Each call returns a unique id, even when called from several threads at once.
    // Relaxed ordering is enough: we only need uniqueness, not ordering with other memory.
    static long getNextId()
    {
        return count.fetch_add(1, std::memory_order_relaxed) + 1;
    }
    bool isValidRequest(JsonRPCInput const& request);

    public:
        Transport(std::istream& in, std::ostream& out, ErrorAction&& errorCB = [](SerializableId const&, int){})
            : input{in}
            , output{out}
            , errorCB{std::move(errorCB)}
        {}
        virtual ~Transport()    {}

        template<typename Action>
        long sendRequest(typename Action::Request const& request, ResponseCB<typename Action::ClientResponse>&& action)
        {
            using Request = typename Action::Request;
            using Resonse = typename Action::ClientResponse;

            long id = getNextId();
            responseMap[id] = [&, id, action = std::move(action)](std::string_view result)
            {
                Resonse        response;
                if (result >> ThorsAnvil::Serialize::jsonImporter(response, inputConfig)) {
                    try
                    {
                        action(response);
                    }
                    catch (...)
                    {
                        LogInfoInternal     log{"me", result};
                        sendError<LogInfo>(id, -32603, "Invalid Params", log, "ThorsAnvil::Nisse::MCP::Transport", "sendRequest", "Application Code Exception");
                    }
                }
                else {
                    LogInfoInternal     log{"me", result};
                    sendError<LogInfo>(id, -32602, "Invalid Params", log, "ThorsAnvil::Nisse::MCP::Transport", "sendRequest", "Invalid Request missing ID in result");
                }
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
        void sendError(SerializableId id, int code, std::string_view message, ErrorData const& data, std::string_view logClass, std::string_view logMethod, std::string_view logMessage)
        {
            ThorsLogInfoWithData(data, logClass, logMethod, logMessage);
            errorCB(id, code);
            output << ThorsAnvil::Serialize::jsonExporter(JsonRPCError<ErrorData>{id, code, message, data}, outputConfig) << "\n";
        }

        bool getRequestOrNotification(JsonRPCInput& request);
};

}

#endif
