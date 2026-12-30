#include "ToolTriggerElicitAsync.h"
#include "ServerIcons.h"
#include "Utility.h"

#include "NisseMCP/Schema.h"

#include <algorithm>
#include <iterator>
#include <sstream>
#include <string>
#include <utility>

namespace MCP = ThorsAnvil::Nisse::MCP;
using namespace std::string_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/trigger-elicitation-request-async.ts
ToolTriggerElicitAsync::ToolTriggerElicitAsync()
{
    name = "trigger-elicitation-request-async";
    title = "Trigger Async Elicitation Request Tool";
    description = "Runs as a task on the io.modelcontextprotocol/tasks extension (protocol version 2026-07-28) that needs "
                  "the user's input: the task waits in status input_required, carrying an elicitation request, until the "
                  "client answers it with tasks/update, then completes with a summary of the answer.";
    icons = toolIcons;
    annotations =
    {
        .readOnlyHint = false,
        .destructiveHint = false,
        .idempotentHint = false,
        .openWorldHint = false,
    };
    inputSchema = MCP::Schema{};
}

static MCP::Strings const   colors = {"red", "orange", "yellow", "green", "blue", "purple"};

void ToolTriggerElicitAsync::askForForm(MCP::ServerType::ServerToolTransport& toolTransport) const
{
    toolTransport.sendInputRequest("form", MCP::Data::ElicitRequestParams{
        "Please provide inputs for the following fields (async task demo):",
        MCP::Schema("")
            .addProperty(MCP::Zod{"name", MCP::Data::PODType::String}
                            .title("Your Name")
                            .description("Enter your name")
                            .isRequired())
            .addProperty(MCP::Zod{"favoriteColor", MCP::Data::PODType::String}
                            .title("Favorite Color")
                            .description("What is your favorite color?")
                            .enumValue({"red", "orange", "yellow", "green", "blue", "purple"}))
            .addProperty(MCP::Zod{"agreeToTerms", MCP::Data::PODType::Boolean}
                            .title("Agree to Terms")
                            .description("Do you agree to the terms and conditions?"))
    });
}

bool ToolTriggerElicitAsync::handleForm(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::ElicitResult const& form) const
{
    if (form.action != MCP::Data::ElicitResultAction::Accept) {
        std::string const   action = (form.action == MCP::Data::ElicitResultAction::Decline) ? "decline" : "cancel";
        toolTransport.sendResponse(MCP::Data::TextContent{.text = "Elicitation " + action + "."});
        return true;
    }

    // The client's answer is not trusted. If it does not fit the form then ask again (return false).
    MCP::Data::MapPODValue const    content  = form.content.value_or(MCP::Data::MapPODValue{});
    MCP::Data::PODValue const&      color    = content["favoriteColor"];
    MCP::Data::PODValue const&      agree    = content["agreeToTerms"];
    std::string const               userName = getFormString(form, "name");
    bool const                      hasColor = content.find("favoriteColor") != std::end(content);
    bool const                      hasAgree = content.find("agreeToTerms") != std::end(content);

    if (userName.empty()) {
        return false;
    }
    if (hasColor && std::find(std::begin(colors), std::end(colors), getFormString(form, "favoriteColor")) == std::end(colors)) {
        return false;
    }
    if (hasAgree && agree.getType() != MCP::Data::PODType::Boolean) {
        return false;
    }

    std::stringstream   summary;
    summary << "Elicitation accept.\nName: " << userName;
    if (hasColor) {
        summary << "\nFavorite color: " << color;
    }
    if (hasAgree) {
        summary << "\nAgreed to terms: " << (agree.getData<bool>() ? "true" : "false");
    }
    toolTransport.sendResponse(MCP::Data::TextContent{.text = std::move(summary).str()});
    return true;
}

// TODO: The TypeScript version runs as a Task: the call returns a task handle and the answer arrives with "tasks/update".
//       NisseMCP does not support that yet. This uses the normal "input_required" result: the client repeats the call with the answer.
//       See Missing.md: Tasks.
void ToolTriggerElicitAsync::call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& /*values*/, MCP::Data::InputResponses const& input)
{
    if (!input.get<MCP::Data::ElicitResult>("form", [&](MCP::Data::ElicitResult const& form){return handleForm(toolTransport, form);})) {
        askForForm(toolTransport);
    }
}
