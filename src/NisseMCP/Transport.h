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
#include <mutex>

namespace ThorsAnvil::Nisse::MCP
{

template<typename Response>
using ResponseCB    = std::function<void(Response&&)>;
using ResponseFunc  = std::function<void(std::string_view)>;
using ResponseMap   = std::map<long, ResponseFunc>;
using ActionFunc    = std::function<void(OptSerializableId const&, std::string_view)>;
using ErrorAction   = std::function<void(OptSerializableId const&, int)>;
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
    OptStringView       exception;
    public:
        LogInfoInternal(std::string_view user, std::string_view input)
            : LogInfo{user}
            , input{input}
        {}
        LogInfoInternal(std::string_view user, std::string_view input, std::string_view exception)
            : LogInfo{user}
            , input{input}
            , exception{exception}
        {}
};

}
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::LogInfo,           user, timestamp);
ThorsAnvil_ExpandTrait(ThorsAnvil::Nisse::MCP::LogInfo, ThorsAnvil::Nisse::MCP::LogInfoInternal, input, exception);

namespace ThorsAnvil::Nisse::MCP
{
class Transport
{
    public:
        static ThorsAnvil::Serialize::PrinterConfig     outputConfig;
        static ThorsAnvil::Serialize::ParserConfig      inputConfig;
    public:

    static std::atomic<long>                        count;

    std::mutex          responseLock;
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
        Transport(std::istream& in, std::ostream& out, ErrorAction&& errorCB = [](OptSerializableId const&, int){})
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
            {
                std::unique_lock    guard(responseLock);
                responseMap[id] = [&, id, action = std::move(action)](std::string_view result)
                {
                    Resonse        response;
                    if (!(result >> ThorsAnvil::Serialize::jsonImporter(response, inputConfig))) {
                        LogInfoInternal     log{"me", result};
                        sendError<LogInfo>(id, -32602, "Invalid Params", log, "ThorsAnvil::Nisse::MCP::Transport", "sendRequest", "Result shape is not the same as expected");
                        return;
                    }
                    try
                    {
                        action(std::move(response));
                    }
                    catch (std::exception const& e)
                    {
                        LogInfoInternal     log{"me", result, e.what()};
                        sendError<LogInfo>(id, -32603, "Internal error", log, "ThorsAnvil::Nisse::MCP::Transport", "sendRequest", "Application Code Exception");
                    }
                    catch (...)
                    {
                        LogInfoInternal     log{"me", result, "unknown"};
                        sendError<LogInfo>(id, -32603, "Internal error", log, "ThorsAnvil::Nisse::MCP::Transport", "sendRequest", "Application Code Exception");
                    }
                };
            }
            // std::cerr << "sendRequest: " << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{id, Action::method, request}, outputConfig) << "\n";
            output << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{id, Action::method, request}, outputConfig) << std::endl;
            return id;
        }
        template<typename Action>
        void sendNotification(typename Action::Request const& request)
        {
            using Request  = typename Action::Request;
            // std::cerr << "sendNotification: " << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{Action::method, request}, outputConfig) << "\n";
            output << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{Action::method, request}, outputConfig) << std::endl;
        }
        template<typename Action>
        void sendResponse(SerializableId id, typename Action::Response const& response)
        {
            using Response = typename Action::Response;
            // std::cerr << "sendResponse: " << ThorsAnvil::Serialize::jsonExporter(JsonRPCResponse<Response const>{std::move(id), response}, outputConfig) << "\n";
            output << ThorsAnvil::Serialize::jsonExporter(JsonRPCResponse<Response const>{std::move(id), response}, outputConfig) << std::endl;
        }
        template<typename ErrorData>
        void sendError(OptSerializableId const& id, int code, std::string_view message, ErrorData const& data)
        {
            errorCB(id, code);
            // std::cerr << "sendError: " << ThorsAnvil::Serialize::jsonExporter(JsonRPCError<ErrorData>{id, code, message, data}, outputConfig) << "\n";
            output << ThorsAnvil::Serialize::jsonExporter(JsonRPCError<ErrorData>{id, code, message, data}, outputConfig) << std::endl;
        }
        template<typename ErrorData>
        void sendError(OptSerializableId const& id, int code, std::string_view message, ErrorData const& data, std::string_view logClass, std::string_view logMethod, std::string_view logMessage)
        {
            ThorsLogInfoWithData(data, logClass, logMethod, logMessage);
            sendError(id, code, message, data);
        }

        bool getRequestOrNotification(JsonRPCInput& request);
};

}

#endif
