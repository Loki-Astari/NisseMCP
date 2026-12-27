#include "ToolTriggerElicitRequest.h"
#include "NisseMCP/DataCommon.h"   // nvim-auto-include
#include "NisseMCP/DataContent.h"   // nvim-auto-include
#include "NisseMCP/DataInput.h"
#include "ServerIcons.h"

#include "NisseMCP/MapPODValue.h"   // nvim-auto-include
#include "NisseMCP/PODValue.h"   // nvim-auto-include
#include "ThorSerialize/JsonThor.h"   // nvim-auto-include

#include <string>

namespace MCP = ThorsAnvil::Nisse::MCP;
using namespace std::string_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/trigger-elicitation-request.ts
ToolTriggerElicitationRequest::ToolTriggerElicitationRequest()
    : schema(buildSchema())
{
    name = "trigger-elicitation-request";
    title = "Trigger Elicitation Request Tool";
    description = "Trigger a Request from the Server for User Elicitation";
    inputSchema = MCP::Schema{};
    icons = toolIcons;
    annotations =
    {
        .readOnlyHint       = false,
        .destructiveHint    = false,
        .idempotentHint     = false,
        .openWorldHint      = false,
    };
}

MCP::Schema ToolTriggerElicitationRequest::buildSchema()
{
    return MCP::Schema("")
                .addProperty(MCP::Zod{"name", MCP::Data::PODType::String}
                                .title("String")
                                .description("Your full, legal name")
                                .isRequired())
                .addProperty(MCP::Zod{"check", MCP::Data::PODType::Boolean}
                                .title("Boolean")
                                .description("Agree to the terms and conditions"))
                .addProperty(MCP::Zod{"firstLine", MCP::Data::PODType::String}
                                .title("String with default")
                                .description("Favorite first line of a story")
                                .defaultValue("It was a dark and stormy night."))
                .addProperty(MCP::Zod{"email", MCP::Data::PODType::String}
                                .title("String with email format")
                                .description("Your email address (will be verified, and never shared with anyone else)")
                                .format(MCP::Data::StringFormat::EMail))
                .addProperty(MCP::Zod{"homepage", MCP::Data::PODType::String}
                                .format(MCP::Data::StringFormat::Uri)
                                .title("String with uri format")
                                .description("Portfolio / personal website"))
                .addProperty(MCP::Zod{"birthdate", MCP::Data::PODType::String}
                                .title("String with date format")
                                .format(MCP::Data::StringFormat::Date)
                                .description("Your date of birth"))
                .addProperty(MCP::Zod{"integer", MCP::Data::PODType::Integer}
                                .title("Integer")
                                .description("Your favorite integer (do not give us your phone number, pin, or other sensitive info)")
                                .minimum(1)
                                .maximum(100)
                                .defaultValue(42L))
                .addProperty(MCP::Zod{"number", MCP::Data::PODType::Number}
                                .title("Number in range 1-1000")
                                .description("Favorite number (there are no wrong answers)")
                                .minimum(0)
                                .maximum(1000)
                                .defaultValue(3.14))
                .addProperty(MCP::Zod{"untitledSingleSelectEnum", MCP::Data::PODType::String}
                                .title("Untitled Single Select Enum")
                                .description("Choose your favorite friend")
                                .enumValue({"Monica", "Rachel", "Joey", "Chandler", "Ross", "Phoebe"})
                                .defaultValue("Monica"))
                .addProperty(MCP::Zod{"untitledMultipleSelectEnum", MCP::Data::PODType::Array}
                                .title("Untitled Multiple Select Enum")
                                .description("Choose your favorite instruments")
                                .minItems(1)
                                .maxItems(3)
                                .items(MCP::Data::PODType::String, MCP::Strings{"Guitar", "Piano", "Violin", "Drums", "Bass"})
                                .defaultArray({"Guitar"}))
#if 0
  untitledMultipleSelectEnum:
  {
    type: "array",
    title: "Untitled Multiple Select Enum",
    description: "Choose your favorite instruments",
    minItems: 1,
    maxItems: 3,
    items:
    {
      type: "string",
      enum : ["Guitar", "Piano", "Violin", "Drums", "Bass"],
    },
    default: ["Guitar"],
  },
#endif
                .addProperty(MCP::Zod{"titledSingleSelectEnum", MCP::Data::PODType::String}
                                .title("Titled Single Select Enum")
                                .description("Choose your favorite hero")
                                .oneOf({{"hero-1", "Superman"}, {"hero-2", "Green Lantern"}, {"hero-3", "Wonder Woman"}})
                                .defaultValue("hero-1"))
#if 0
  titledSingleSelectEnum:
  {
    type: "string",
    title: "Titled Single Select Enum",
    description: "Choose your favorite hero",
    oneOf: [
      { const: "hero-1", title: "Superman" },
      { const: "hero-2", title: "Green Lantern" },
      { const: "hero-3", title: "Wonder Woman" },
    ],
    default: "hero-1",
  },
#endif
                .addProperty(MCP::Zod{"titledMultipleSelectEnum", MCP::Data::PODType::Array}
                                .title("Titled Multiple Select Enum")
                                .description("Choose your favorite types of fish")
                                .minItems(1)
                                .maxItems(3)
                                .items(MCP::Data::PODType::String, {}, MCP::Data::ValueOptions{{"fish-1", "Tuna"}, {"fish-2", "Salmon"}, {"fish-3", "Trout"}})
                                .defaultArray({"fish-1"}))
#if 0
  titledMultipleSelectEnum:
  {
    type: "array",
    title: "Titled Multiple Select Enum",
    description: "Choose your favorite types of fish",
    minItems: 1,
    maxItems: 3,
    items:
    {
      anyOf: [
        { const: "fish-1", title: "Tuna" },
        { const: "fish-2", title: "Salmon" },
        { const: "fish-3", title: "Trout" },
      ],
    },
    default: ["fish-1"],
  },
#endif
                .addProperty(MCP::Zod{"legacyTitledEnum", MCP::Data::PODType::String}
                                .title("Legacy Titled Single Select Enum")
                                .description("Choose your favorite type of pet")
                                .enumValue({"pet-1", "pet-2", "pet-3", "pet-4", "pet-5"})
                                .enumName({"Cats", "Dogs", "Birds", "Fish", "Reptiles"})
                                .defaultValue("pet-1"));
#if 0
  legacyTitledEnum:
  {
    type: "string",
    title: "Legacy Titled Single Select Enum",
    description: "Choose your favorite type of pet",
    enum : ["pet-1", "pet-2", "pet-3", "pet-4", "pet-5"],
    enumNames: ["Cats", "Dogs", "Birds", "Fish", "Reptiles"],
    default: "pet-1",
  },
#endif
}

std::vector<std::string> ToolTriggerElicitationRequest::summarize(MCP::Data::MapPODValue const& content)
{
    static std::vector<std::pair<std::string, std::string>> const summaryLabels
    {
        {"name", "Name"},
        {"check", "Agreed to terms"},
        {"firstLine", "Favorite first line"},
        {"email", "Email"},
        {"homepage", "Homepage"},
        {"birthdate", "Birthdate"},
        {"integer", "Favorite integer"},
        {"number", "Favorite number"},
        {"untitledSingleSelectEnum", "Favorite friend"},
        {"untitledMultipleSelectEnum", "Favorite instruments"},
        {"titledSingleSelectEnum", "Favorite hero"},
        {"titledMultipleSelectEnum", "Favorite fish"},
        {"legacyTitledEnum", "Favorite pet"},
    };

    std::vector<std::string> result;
    for (auto const& item: summaryLabels) {
        auto const& index = item.first;
        auto const& name  = item.second;

        auto find = content.find(index);
        if (find == std::end(content)) {
            continue;
        }
        result.emplace_back(std::format("- {}: {}", name, find->second));
    }
    return result;
}

void ToolTriggerElicitationRequest::call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& /*values*/, MCP::Data::InputResponses const& input)
{
    using namespace std::string_literals;
    if (input.empty()) {
        toolTransport.sendInputRequest("form"s, MCP::Data::ElicitParams{"Please provide inputs for the following fields:", schema});
        return;
    }

    auto find = input.find("form"s);
    if (find == std::end(input)) {
        return;
    }

    MCP::Data::InputResponseRequest const& formAnswer = find->second;

    std::vector<MCP::Data::ContentBlock>    content;
    if (formAnswer.action == MCP::Data::Action::Accept) {

        content.push_back(MCP::Data::TextContent{"✅ User provided the requested information!"s, {}, {}});

        std::vector<std::string> lines = summarize(formAnswer.content.value_or({}));
        std::stringstream  output;
        output << "User inputs:\n";
        for (auto const& line: lines) {
            output << line << "\n";
        }
        content.push_back(MCP::Data::TextContent{output.str(), {}, {}});
    }
    else if (formAnswer.action == MCP::Data::Action::Decline) {
        content.push_back(MCP::Data::TextContent{"❌ User declined to provide the requested information.", {}, {}});
    }
    else if (formAnswer.action == MCP::Data::Action::Cancel) {
        content.push_back(MCP::Data::TextContent{"⚠️ User cancelled the elicitation dialog.", {}, {}});
    }

    std::stringstream json;
    json << "\nRaw result: " << ThorsAnvil::Serialize::jsonExporter(formAnswer);

    content.push_back(MCP::Data::TextContent{json.str(), {}, {}});

    toolTransport.sendResponse(content);
}

#if 0
/**
 * The label each field gets in the summary of an accepted form. Keyed by the
 * form's own field names, so a field added to or removed from the form fails
 * to compile until its label follows, and the summary cannot drift from the
 * form again (#5209).
 */
const summaryLabels: Record<keyof typeof properties, string> =
{
  name: "Name",
  check: "Agreed to terms",
  firstLine: "Favorite first line",
  email: "Email",
  homepage: "Homepage",
  birthdate: "Birthdate",
  integer: "Favorite integer",
  number: "Favorite number",
  untitledSingleSelectEnum: "Favorite friend",
  untitledMultipleSelectEnum: "Favorite instruments",
  titledSingleSelectEnum: "Favorite hero",
  titledMultipleSelectEnum: "Favorite fish",
  legacyTitledEnum: "Favorite pet",
};

/**
 * One summary line per form field the user answered, in the form's order.
 * A field the form does not define is left out, whatever the client sent.
 */
const summarize = (userData: Record<string, unknown>): string[] =>
  (Object.keys(properties) as (keyof typeof properties)[])
    .filter((field) => userData[field] !== undefined)
    .map((field) =>
    {
      const value = userData[field];
      const shown = Array.isArray(value) ? value.join(", ") : String(value);
      return `- ${summaryLabels[field]}: ${shown}`;
    });

/**
 * Registers the 'trigger-elicitation-request' tool.
 *
 * The tool needs a client that supports form-mode elicitation. On a 2025-era
 * connection the server factory registers it only for a client that declared
 * `elicitation.form`, or an `elicitation` object with neither `form` nor
 * `url`, which the spec treats as form mode for backwards compatibility; a
 * client that declared only `elicitation.url` does not get it (#4985). On
 * 2026-07-28 the SDK refuses the embedded request (-32021) of a client whose
 * request did not declare form-mode elicitation.
 *
 * The first round sends the form. The retry reads the user's response, which
 * may be acceptance with content, decline, or cancellation of the dialog, and
 * returns a structured summary with the raw result for debugging.
 *
 * @param {McpServer} server - The McpServer instance where the tool will be registered.
 */
export const registerTriggerElicitationRequestTool = (server: McpServer) =>
{
  server.registerTool(
    name,
    config,
    async (_args, ctx): Promise<CallToolResult | inputRequiredResult> =>
    {
      const answer = inputResponse(ctx.mcpReq.inputResponses, "form");

      // First round: show the user the form
      if (answer.kind !== "elicit")
      {
        return inputRequired(
        {
          inputRequests:
          {
            form: inputRequired.elicit(
            {
              message: "Please provide inputs for the following fields:",
              requestedSchema,
            }),
          },
        });
      }

      // The answer as the client sent it, for the debugging output
      const rawResult =
      {
        action: answer.action,
        ...(answer.content !== undefined && { content: answer.content }),
      };

      // Handle different response actions
      const content: CallToolResult["content"] = [];

      if (answer.action === "accept" && answer.content)
      {
        content.push(
        {
          type: "text",
          text: `✅ User provided the requested information!`,
        });

        // Only access answer.content when action is accept
        const lines = summarize(answer.content);

        content.push(
        {
          type: "text",
          text: `User inputs:\n${lines.join("\n")}`,
        });
      } else if (answer.action === "decline")
      {
        content.push(
        {
          type: "text",
          text: `❌ User declined to provide the requested information.`,
        });
      } else if (answer.action === "cancel")
      {
        content.push(
        {
          type: "text",
          text: `⚠️ User cancelled the elicitation dialog.`,
        });
      }

      // Include raw result for debugging
      content.push(
      {
        type: "text",
        text: `\nRaw result: ${JSON.stringify(rawResult, null, 2)}`,
      });

      return { content };
    },
  );
};
#endif
