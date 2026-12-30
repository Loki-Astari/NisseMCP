#include "ToolTriggerLongRunning.h"
#include "ServerIcons.h"
#include "Utility.h"

#include "NisseMCP/Schema.h"

#include <chrono>
#include <format>
#include <string>
#include <thread>

namespace MCP = ThorsAnvil::Nisse::MCP;
using namespace std::string_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/trigger-long-running-operation.ts
ToolTriggerLongRunning::ToolTriggerLongRunning()
{
    name = "trigger-long-running-operation";
    title = "Trigger Long Running Operation Tool";
    description = "Demonstrates a long running operation with progress updates.";
    icons = toolIcons;
    annotations =
    {
        .readOnlyHint = true,
        .destructiveHint = false,
        .idempotentHint = true,
        .openWorldHint = false,
    };
    inputSchema = MCP::Schema{}
                    .addProperty(MCP::Zod{"duration", MCP::Data::PODType::Number}
                                    .range(0, 60)
                                    .defaultValue(10L)
                                    .description("Duration of the operation in seconds"))
                    .addProperty(MCP::Zod{"steps", MCP::Data::PODType::Number}
                                    .range(1, 1000)
                                    .defaultValue(5L)
                                    .description("Number of steps in the operation"));
}

void ToolTriggerLongRunning::call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& /*input*/)
{
    // Note: The server handles one request at a time, so nothing else is answered while this sleeps.
    //       It can't be cancelled either. That is why the schema has limits (the TypeScript version has none).
    double const    duration = values["duration"];
    double const    steps    = values["steps"];
    std::chrono::duration<double> const  stepDuration{duration / steps};

    for (double step = 1; step < steps + 1; ++step) {
        std::this_thread::sleep_for(stepDuration);
        // TODO: If the request has a progressToken send "notifications/progress" {progressToken, progress: step, total: steps}
        //       See Missing.md: Progress notifications.
    }

    toolTransport.sendResponse(MCP::Data::TextContent{.text = std::format("Long running operation completed. Duration: {} seconds, Steps: {}.", duration, steps)});
}
