#include "ToolTriggerLogMessages.h"
#include "ServerIcons.h"
#include "Utility.h"

#include "NisseMCP/DataCommon.h"
#include "NisseMCP/Schema.h"
#include "ThorSerialize/JsonThor.h"

namespace MCP = ThorsAnvil::Nisse::MCP;
using namespace std::string_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/trigger-log-messages.ts
ToolTriggerLogMessages::ToolTriggerLogMessages()
{
    name = "trigger-log-messages";
    title = "Trigger Log Messages Tool";
    description = "Sends one log message at each logging level during the call. On protocol version 2026-07-28 only "
                  "the messages at or above the level the request names in _meta (io.modelcontextprotocol/logLevel) "
                  "are sent, and none if it names no level; a 2025-era client gets those at or above the level it set "
                  "with logging/setLevel. Deprecated: logging is deprecated as of protocol version 2026-07-28.";
    icons = toolIcons;
    annotations =
    {
        .readOnlyHint = true,
        .destructiveHint = false,
        .idempotentHint = true,
        .openWorldHint = false,
    };
    inputSchema = MCP::Schema{};
}

void ToolTriggerLogMessages::call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& /*values*/, MCP::Data::InputResponses const& /*input*/)
{
    static const MCP::Data::LoggingLevel levels[]= {MCP::Data::LoggingLevel::Debug,
                                                    MCP::Data::LoggingLevel::Info,
                                                    MCP::Data::LoggingLevel::Notice,
                                                    MCP::Data::LoggingLevel::Warning,
                                                    MCP::Data::LoggingLevel::Error,
                                                    MCP::Data::LoggingLevel::Critical,
                                                    MCP::Data::LoggingLevel::Alert,
                                                    MCP::Data::LoggingLevel::Emergency
                                                   };

    std::stringstream all;
    for (auto level: levels) {
        all << ThorsAnvil::Serialize::jsonExporter(level) << ", ";
        std::stringstream logger;
        logger << ThorsAnvil::Serialize::jsonExporter(level) << "-level message";

        using namespace std::string_literals;
        toolTransport.sendLog(level, logger.str(), "everything"s);
    }
    toolTransport.sendResponse(MCP::Data::TextContent{.text = std::format("Sent one log message at each of {} levels ({}). The ones below this request's log level were dropped.", std::size(levels), all.str())});
}
