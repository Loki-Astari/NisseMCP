#include "ToolTriggerUrlElicitation.h"
#include "ServerIcons.h"
#include "Utility.h"

#include "NisseMCP/Schema.h"
#include "ThorSerialize/JsonThor.h"

#include <format>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace MCP = ThorsAnvil::Nisse::MCP;
using namespace std::string_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/trigger-url-elicitation.ts
ToolTriggerUrlElicitation::ToolTriggerUrlElicitation()
{
    name = "trigger-url-elicitation";
    title = "Trigger URL Elicitation Tool";
    description = "Trigger a URL elicitation so the client can direct the user to a browser flow. "
                  "Supports two mechanisms: the request path (elicitation/create, default) which awaits the user's "
                  "response, and the error path (UrlElicitationRequiredError, -32042) which signals the client "
                  "to handle URL elicitation via the error response. Set errorPath=true to use the error path. "
                  "On protocol version 2026-07-28 the server instead returns the URL elicitation in-band (input_required).";
    icons = toolIcons;
    annotations =
    {
        .readOnlyHint = false,
        .destructiveHint = false,
        .idempotentHint = false,
        .openWorldHint = true,
    };
    inputSchema = MCP::Schema{}
                    .addProperty(MCP::Zod{"url", MCP::Data::PODType::String}
                                    .format(MCP::Data::StringFormat::Uri)
                                    .description("The URL the user should open")
                                    .isRequired())
                    .addProperty(MCP::Zod{"message", MCP::Data::PODType::String}
                                    .defaultValue("Please open the link to complete this action.")
                                    .description("Message shown to the user before opening the URL"))
                    .addProperty(MCP::Zod{"elicitationId", MCP::Data::PODType::String}
                                    .description("Optional explicit elicitation ID. 2025-era clients only: the "
                                                 "2026-07-28 in-band request carries no elicitation ID."))
                    .addProperty(MCP::Zod{"errorPath", MCP::Data::PODType::Boolean}
                                    .defaultValue(false)
                                    .description("Controls which elicitation mechanism is used. 2025-era clients only: protocol version "
                                                 "2026-07-28 has no -32042 error, so there both settings use the in-band input_required flow."));
}

bool ToolTriggerUrlElicitation::handleForm(MCP::ServerType::ServerToolTransport& toolTransport, std::string const& url, MCP::Data::ElicitResult const& form) const
{
    std::string text;
    switch (form.action)
    {
        case MCP::Data::ElicitResultAction::Accept:     text = std::format("✅ User completed the URL elicitation flow.\nURL: {}", url);break;
        case MCP::Data::ElicitResultAction::Decline:    text = "❌ User declined to open the URL.";break;
        case MCP::Data::ElicitResultAction::Cancel:     text = "⚠️ User cancelled the URL elicitation.";break;
    }

    std::stringstream json;
    json << "\nRaw result: " << ThorsAnvil::Serialize::jsonExporter(form);

    toolTransport.sendResponse(std::vector<MCP::Data::ContentBlock>{
        MCP::Data::TextContent{std::move(text), {}, {}},
        MCP::Data::TextContent{std::move(json).str(), {}, {}}
    });
    return true;
}

void ToolTriggerUrlElicitation::call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& input)
{
    // This is the 2026-07-28 flow. So "elicitationId" and "errorPath" are accepted but not used.
    std::string const&  url     = values["url"].getData<std::string>();
    std::string const&  message = values["message"].getData<std::string>();

    if (!input.get<MCP::Data::ElicitResult>("url", [&](MCP::Data::ElicitResult const& form){return handleForm(toolTransport, url, form);})) {
        toolTransport.sendInputRequest("url", MCP::Data::ElicitRequestParams{message, url});
    }
}
