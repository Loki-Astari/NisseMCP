#include "ToolTriggerMultiStepElicit.h"
#include "ServerIcons.h"
#include "Utility.h"

#include "NisseMCP/Schema.h"

#include <algorithm>
#include <charconv>
#include <cstddef>
#include <format>
#include <iterator>
#include <string>
#include <string_view>
#include <system_error>

namespace MCP = ThorsAnvil::Nisse::MCP;
using namespace std::string_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/trigger-multi-step-elicitation.ts
ToolTriggerMultiStepElicit::ToolTriggerMultiStepElicit()
{
    name = "trigger-multi-step-elicitation";
    title = "Trigger Multi-Step Elicitation Tool";
    description = "Asks the user for their name, then for a favorite color addressed to them by that name, carrying "
                  "the first answer to the second round in requestState. Demonstrates multi-round-trip requests "
                  "(input_required) and requestState on protocol version 2026-07-28; 2025-era clients get the same "
                  "flow as elicitation requests.";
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

// Each retry only holds the answers from the last round. So the name has to travel with the color question.
// TODO: The TypeScript version puts the name in "requestState" (signed, with an expiry time).
//       A tool can't send or read requestState yet, so the name is put in the key of the color request.
//       The client must return the key unchanged, but nothing checks that it did. That is fine for this demo
//       but don't copy this for anything that has to trust the value.
//       See Missing.md: requestState.
static std::string const    nameKey     = "name";
static std::string const    colorKey    = "color:";
static MCP::Strings const   colors      = {"red", "green", "blue"};

// The name is hex encoded in the key.
// The serializer does not escape keys, so a name with a quote in it would generate broken JSON.
// See Missing.md: JSON keys are not escaped.
static std::string encodeName(std::string const& value)
{
    std::string     result;
    for (unsigned char c: value) {
        result += std::format("{:02x}", static_cast<unsigned int>(c));
    }
    return result;
}

// Returns an empty string if the client sent something we did not generate.
static std::string decodeName(std::string_view hex)
{
    std::string     result;
    if (hex.size() % 2 != 0) {
        return "";
    }
    for (std::size_t loop = 0; loop < hex.size(); loop += 2) {
        unsigned int        value = 0;
        char const* const   begin = hex.data() + loop;
        auto const          read  = std::from_chars(begin, begin + 2, value, 16);
        if (read.ec != std::errc{} || read.ptr != begin + 2) {
            return "";
        }
        result += static_cast<char>(value);
    }
    return result;
}

static std::string trim(std::string const& value)
{
    static char const* const    space = " \t\r\n\v\f";
    std::size_t const   first = value.find_first_not_of(space);
    if (first == std::string::npos) {
        return "";
    }
    return value.substr(first, value.find_last_not_of(space) - first + 1);
}

void ToolTriggerMultiStepElicit::askForName(MCP::ServerType::ServerToolTransport& toolTransport, std::string const& message) const
{
    toolTransport.sendInputRequest(nameKey, MCP::Data::ElicitRequestParams{
        message,
        MCP::Schema("").addProperty(MCP::Zod{"name", MCP::Data::PODType::String}
                                        .description("Your name")
                                        .isRequired())
    });
}

void ToolTriggerMultiStepElicit::askForColor(MCP::ServerType::ServerToolTransport& toolTransport, std::string const& userName) const
{
    toolTransport.sendInputRequest(colorKey + encodeName(userName), MCP::Data::ElicitRequestParams{
        std::format("Thanks, {}. Which color do you like best?", userName),
        MCP::Schema("").addProperty(MCP::Zod{"color", MCP::Data::PODType::String}
                                        .description("Your favorite of the three")
                                        .enumValue({"red", "green", "blue"})
                                        .isRequired())
    });
}

void ToolTriggerMultiStepElicit::stopped(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::ElicitResultAction action, std::string const& step) const
{
    std::string const   actionName = (action == MCP::Data::ElicitResultAction::Decline) ? "decline" : "cancel";

    toolTransport.isError(true);
    toolTransport.sendResponse(MCP::Data::TextContent{.text = std::format("Stopped: the user chose {} at {}.", actionName, step)});
}

bool ToolTriggerMultiStepElicit::handleName(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::ElicitResult const& form) const
{
    if (form.action != MCP::Data::ElicitResultAction::Accept) {
        stopped(toolTransport, form.action, "the name question");
        return true;
    }

    std::string const   userName = trim(getFormString(form, "name"));
    if (userName.empty()) {
        askForName(toolTransport, "A name is required. What is your name?");
    }
    else {
        askForColor(toolTransport, userName);
    }
    return true;
}

bool ToolTriggerMultiStepElicit::handleColor(MCP::ServerType::ServerToolTransport& toolTransport, std::string const& userName, MCP::Data::ElicitResult const& form) const
{
    if (form.action != MCP::Data::ElicitResultAction::Accept) {
        stopped(toolTransport, form.action, "the color question");
        return true;
    }

    std::string const   color = getFormString(form, "color");
    if (std::find(std::begin(colors), std::end(colors), color) == std::end(colors)) {
        askForColor(toolTransport, userName);
    }
    else {
        // TODO: The TypeScript version also returns structuredContent {name, color}.
        //       See Missing.md: Text and structured content together.
        toolTransport.sendResponse(MCP::Data::TextContent{.text = std::format("{}'s favorite color is {}.", userName, color)});
    }
    return true;
}

void ToolTriggerMultiStepElicit::call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& /*values*/, MCP::Data::InputResponses const& input)
{
    // Round 3: We have the color (and the name is in the key).
    for (auto const& response: input) {
        if (response.first.starts_with(colorKey)) {
            std::string const   userName = decodeName(std::string_view{response.first}.substr(colorKey.size()));
            if (userName.empty()) {
                break;
            }
            if (!input.get<MCP::Data::ElicitResult>(response.first, [&](MCP::Data::ElicitResult const& form){return handleColor(toolTransport, userName, form);})) {
                askForColor(toolTransport, userName);
            }
            return;
        }
    }
    // Round 2: We have the name.
    if (input.get<MCP::Data::ElicitResult>(nameKey, [&](MCP::Data::ElicitResult const& form){return handleName(toolTransport, form);})) {
        return;
    }
    // Round 1: We have nothing.
    askForName(toolTransport, "What is your name?");
}
