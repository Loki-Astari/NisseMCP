#include "ToolSimulateResearchQuery.h"
#include "NisseMCP/NisseMCPConfig.h"
#include "NisseMCP/PODValue.h"
#include "ServerIcons.h"
#include "Utility.h"

#include "NisseMCP/Schema.h"

#include <algorithm>
#include <cctype>
#include <format>
#include <iterator>
#include <sstream>
#include <string>
#include <utility>

namespace MCP = ThorsAnvil::Nisse::MCP;
using namespace std::string_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/simulate-research-query.ts
ToolSimulateResearchQuery::ToolSimulateResearchQuery()
{
    name = "simulate-research-query";
    title = "Simulate Research Query";
    description = "Simulates a deep research operation that gathers, analyzes, and synthesizes information. "
                  "Runs as a task on the io.modelcontextprotocol/tasks extension (protocol version 2026-07-28): "
                  "the call returns a task handle, and the client polls tasks/get as the task moves through four stages. "
                  "If 'ambiguous' is true and the client supports elicitation, the task pauses with status "
                  "input_required until the client answers its clarification request with tasks/update.";
    icons = toolIcons;
    annotations =
    {
        .readOnlyHint = false,
        .destructiveHint = false,
        .idempotentHint = false,
        .openWorldHint = false,
    };
    inputSchema = MCP::Schema{}
                    .addProperty(MCP::Zod{"topic", MCP::Data::PODType::String}
                                    .maxLength(1000)
                                    .description("The research topic to investigate (at most 1,000 characters; the task keeps it until it expires")
                                    .isRequired()
                                )
                    .addProperty(MCP::Zod{"ambiguous", MCP::Data::PODType::Boolean}
                                    .defaultValue(false)
                                    .description("Simulate an ambiguous query that requires clarification (triggers input_required status")
                                );
}

// The possible meanings of the topic that the user can choose between.
MCP::Data::ValueOptions ToolSimulateResearchQuery::getInterpretationsForTopic(std::string const& topic)
{
    std::string lowerTopic{topic};
    std::transform(std::begin(lowerTopic), std::end(lowerTopic), std::begin(lowerTopic), [](unsigned char c){return static_cast<char>(std::tolower(c));});

    if (lowerTopic.find("python") != std::string::npos) {
        return {
                    {"programming", "Python programming language"},
                    {"snake",       "Python snake species"},
                    {"comedy",      "Monty Python comedy group"},
               };
    }
    return {
                {"technical",   "Technical/scientific perspective"},
                {"historical",  "Historical perspective"},
                {"current",     "Current events/news perspective"},
           };
}

// The form used to ask the user which interpretation they want.
MCP::Schema ToolSimulateResearchQuery::buildClarificationSchema(std::string const& topic)
{
    return MCP::Schema("")
                .addProperty(MCP::Zod{"interpretation", MCP::Data::PODType::String}
                                .title("Clarification")
                                .description("Which interpretation of the topic do you mean?")
                                .oneOf(getInterpretationsForTopic(topic))
                                .isRequired());
}

// Empty:   The client has not replied to the clarification request (so we need to ask).
// Value:   What the reply means. A reply we can't use still counts as a reply, so we never ask twice.
MCP::OptString ToolSimulateResearchQuery::clarificationFrom(MCP::Data::InputResponses const& input, std::string const& topic)
{
    if (input.find("clarification") == std::end(input)) {
        return {};
    }

    std::string result = "No usable answer - using default interpretation";
    input.get<MCP::Data::ElicitResult>("clarification", [&](MCP::Data::ElicitResult const& form)
    {
        switch (form.action)
        {
            case MCP::Data::ElicitResultAction::Decline:    result = "User declined - using default interpretation";break;
            case MCP::Data::ElicitResultAction::Cancel:     result = "User cancelled - using default interpretation";break;
            case MCP::Data::ElicitResultAction::Accept:
            {
                // Only accept an answer that we offered.
                MCP::Data::MapPODValue const    content = form.content.value_or(MCP::Data::MapPODValue{});
                MCP::Data::PODValue const&      answer  = content["interpretation"];
                for (auto const& option: getInterpretationsForTopic(topic)) {
                    if (answer == MCP::Data::PODValue{option.constValue}) {
                        result = option.constValue;
                    }
                }
                break;
            }
        }
        return true;
    });
    return result;
}

std::string ToolSimulateResearchQuery::generateResearchReport(std::string const& topic, MCP::OptString const& clarification)
{
    static std::string const stages[] = {"Gathering sources", "Analyzing content", "Synthesizing findings", "Generating report"};

    std::stringstream   report;
    report << "# Research Report: " << topic;
    if (clarification.has_value()) {
        report << " (" << clarification.value() << ")";
    }
    report << "\n\n## Research Parameters\n"
           << "- **Topic**: " << topic << "\n";
    if (clarification.has_value()) {
        report << "- **Clarification**: " << clarification.value() << "\n";
    }

    report << "\n## Synthesis\n"
           << "This research query was processed through " << std::size(stages) << " stages:\n";
    int count = 0;
    for (auto const& stage: stages) {
        report << "- Stage " << ++count << ": " << stage << " ✓\n";
    }

    // The TypeScript version describes the Tasks extension here.
    // This describes what this implementation actually does.
    report << "\n---\n\n## About This Demo\n";
    if (clarification.has_value()) {
        report << "The query was ambiguous, so the first `tools/call` returned `resultType: \"input_required\"`\n"
               << "carrying an elicitation request. The client repeated the call with the answer in `inputResponses`\n"
               << "(\"" << clarification.value() << "\"), and that second call returned this report.\n";
    }
    else {
        report << "The query needed no clarification, so `tools/call` returned this report directly.\n";
    }
    report << "\n*This is a simulated research report from the Everything MCP Server.*\n";

    return std::move(report).str();
}

// TODO: The TypeScript version runs as a Task (the io.modelcontextprotocol/tasks extension).
//       NisseMCP does not support that yet, so there is no task handle, no polling and no one second stages.
//       The clarification uses the normal "input_required" result (see ToolTriggerElicitationRequest).
void ToolSimulateResearchQuery::call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& input)
{
    std::string const&  topic     = values["topic"].getData<std::string>();
    bool const          ambiguous = values["ambiguous"];
    MCP::OptString      clarification;

    // TODO: The TypeScript version ignores "ambiguous" if the client does not support elicitation.
    //       A tool can't currently see the client capabilities.
    if (ambiguous) {
        clarification = clarificationFrom(input, topic);
        if (!clarification.has_value()) {
            // First call. Ask the question. The client will repeat the call with the answer.
            toolTransport.sendInputRequest("clarification", MCP::Data::ElicitRequestParams{
                std::format("The research query \"{}\" could have multiple interpretations. Please clarify what you're looking for:", topic),
                buildClarificationSchema(topic)
            });
            return;
        }
    }

    toolTransport.sendResponse(MCP::Data::TextContent{.text = generateResearchReport(topic, clarification)});
}
