#include "ToolTriggerSamplingRequest.h"
#include "NisseMCP/DataCommon.h"   // nvim-auto-include
#include "NisseMCP/DataContent.h"   // nvim-auto-include
#include "NisseMCP/NisseMCPConfig.h"
#include "NisseMCP/PODValue.h"
#include "ServerIcons.h"
#include "Utility.h"

#include "NisseMCP/Schema.h"
#include "ThorSerialize/JsonThor.h"   // nvim-auto-include

#include <string>
#include <variant>

namespace MCP = ThorsAnvil::Nisse::MCP;
using namespace std::string_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/trigger-sampling-request.ts
ToolTriggerSamplingRequest::ToolTriggerSamplingRequest()
{
    name = "trigger-sampling-request";
    title = "Trigger Sampling Request Tool";
    description = "Trigger a Request from the Server for LLM Sampling. Deprecated: Sampling is deprecated as of protocol "
                  "version 2026-07-28. The server asks with a multi-round-trip request on every protocol version.";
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
                                    .description("The prompt to send to the LLM")
                                    .isRequired())
                    .addProperty(MCP::Zod{"maxTokens", MCP::Data::PODType::Number}
                                    .defaultValue(100L)
                                    .description("Maximum number of tokens to generate"));
}

void ToolTriggerSamplingRequest::call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& input)
{
    auto find = input.find("sampling");
    if (find != std::end(input)) {
        MCP::Data::ElicitResult const& elicit = std::get<MCP::Data::ElicitResult>(find->second);
        MCP::Data::MapPODValue const&  answer = elicit.content.value_or({});
        std::stringstream   json;
        json << ThorsAnvil::Serialize::jsonExporter(answer["result"]);
        toolTransport.sendResponse(MCP::Data::TextContent{.text = std::format("LLM sampling result: \n{}", json.str())});
        return;
    }

    MCP::Data::PODValue const& maxTokens = values["maxTokens"];
    MCP::Data::PODValue const& prompt    = values["prompt"];

    toolTransport.sendInputRequest("sampling", MCP::Data::CreateMessageRequestParams
                                               {
                                                    .messages =
                                                    {
                                                        {
                                                            .role = MCP::Data::Role::user,
                                                            .content = MCP::Data::TextContent{std::format("Resource {} context: {}", name, prompt), {}, {}}
                                                        }
                                                    },
                                                    .systemPrompt = "You are a helpful test server.",
                                                    .temperature = 0.7,
                                                    .maxTokens = maxTokens,
                                               });
}

#if 0
export const registerTriggerSamplingRequestTool = (server: McpServer) =>
{
  server.registerTool(
    name,
    config,
    async (args, ctx): Promise<CallToolResult | InputRequiredResult> =>
    {
      const { prompt, maxTokens } = TriggerSamplingRequestSchema.parse(args);
      const answer = inputResponse(ctx.mcpReq.inputResponses, "sampling");

      // First round: ask the client to sample
      if (answer.kind !== "sampling")
      {
        return inputRequired(
        {
          inputRequests:
          {
            sampling: inputRequired.createMessage(
            {
              messages: [
                {
                  role: "user",
                  content:
                  {
                    type: "text",
                    text: `Resource ${name} context: ${prompt}`,
                  },
                },
              ],
              systemPrompt: "You are a helpful test server.",
              maxTokens,
              temperature: 0.7,
            }),
          },
        });
      }
    },
  );
};
#endif
