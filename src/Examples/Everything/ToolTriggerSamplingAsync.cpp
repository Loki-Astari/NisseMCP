#include "ToolTriggerSamplingAsync.h"
#include "ServerIcons.h"
#include "Utility.h"

#include "NisseMCP/Schema.h"
#include "ThorSerialize/JsonThor.h"

#include <format>
#include <sstream>
#include <string>

namespace MCP = ThorsAnvil::Nisse::MCP;
using namespace std::string_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/trigger-sampling-request-async.ts
ToolTriggerSamplingAsync::ToolTriggerSamplingAsync()
{
    name = "trigger-sampling-request-async";
    title = "Trigger Async Sampling Request Tool";
    description = "Runs as a task on the io.modelcontextprotocol/tasks extension (protocol version 2026-07-28) that needs an "
                  "LLM completion: the task waits in status input_required, carrying a sampling request, until the client "
                  "answers it with tasks/update, then completes with the result. Deprecated: Sampling is deprecated as of "
                  "protocol version 2026-07-28.";
    icons = toolIcons;
    annotations =
    {
        .readOnlyHint = false,
        .destructiveHint = false,
        .idempotentHint = false,
        .openWorldHint = true,
    };
    inputSchema = MCP::Schema{}
                    .addProperty(MCP::Zod{"prompt", MCP::Data::PODType::String}
                                    .maxLength(10000)
                                    .description("The prompt to send to the LLM (at most 10,000 characters; the task keeps it until it expires)")
                                    .isRequired())
                    .addProperty(MCP::Zod{"maxTokens", MCP::Data::PODType::Integer}
                                    .defaultValue(100L)
                                    .description("Maximum number of tokens to generate"));
}

bool ToolTriggerSamplingAsync::handleSample(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::CreateMessageResult const& sample) const
{
    std::stringstream   json;
    json << ThorsAnvil::Serialize::jsonExporter(sample);

    toolTransport.sendResponse(MCP::Data::TextContent{.text = std::format("LLM sampling result: \n{}", json.str())});
    return true;
}

// TODO: The TypeScript version runs as a Task: the call returns a task handle and the answer arrives with "tasks/update".
//       NisseMCP does not support that yet. This uses the normal "input_required" result: the client repeats the call with the answer.
//       See Missing.md: Tasks.
void ToolTriggerSamplingAsync::call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& input)
{
    if (input.get<MCP::Data::CreateMessageResult>("sampling", [&](MCP::Data::CreateMessageResult const& sample){return handleSample(toolTransport, sample);})) {
        return;
    }

    toolTransport.sendInputRequest("sampling", MCP::Data::CreateMessageRequestParams
                                               {
                                                    .messages =
                                                    {
                                                        {
                                                            .role = MCP::Data::Role::user,
                                                            .content = MCP::Data::TextContent{std::format("Resource {} context: {}", name, values["prompt"]), {}, {}}
                                                        }
                                                    },
                                                    .systemPrompt = "You are a helpful test server.",
                                                    .temperature = 0.7,
                                                    .maxTokens = values["maxTokens"],
                                               });
}
