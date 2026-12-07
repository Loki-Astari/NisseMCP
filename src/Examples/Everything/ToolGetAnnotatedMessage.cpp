#include "ToolGetAnnotatedMessage.h"
#include "ServerIcons.h"
#include "Utility.h"

#include "NisseMCP/Schema.h"

#include <string>
#include <variant>

namespace MCP = ThorsAnvil::Nisse::MCP;
using namespace std::string_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/get-annotated-message.ts
ToolGetAnnotatedMessage::ToolGetAnnotatedMessage()
{
    name = "get-annotated-message";
    title = "Get Annotated Message Tool";
    description = "Demonstrates how annotations can be used to provide metadata about content.";
    icons = toolIcons;
    annotations =
    {
        .readOnlyHint = true, // This tool only returns data, no side effects
        .destructiveHint = false, // Does not delete or modify anything
        .idempotentHint = true, // Same input always produces same output
        .openWorldHint = false, // Does not interact with external systems
    };
    inputSchema = MCP::Schema{}
                    .addProperty(MCP::Zod{"messageType", MCP::Data::PODType::String}
                                            .description("Type of message to demonstrate different annotation patterns")
                                            .enumValue({"error", "success", "debug"}))
                    .addProperty(MCP::Zod{"includeImage", MCP::Data::PODType::Boolean}
                                            .description("Whether to include an example image")
                                            .defaultValue(false));
}

void ToolGetAnnotatedMessage::call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values)
{
    static const std::string mcpTinyImage =
  "iVBORw0KGgoAAAANSUhEUgAAABQAAAAUCAYAAACNiR0NAAAAeGVYSWZNTQAqAAAACAAFARIAAwAAAAEAAQAAARoABQAAAAEAAABKARsABQAAAAEAAABSASgAAwAAAAEAAgAAh2kABAAAAAEAAABaAAAAAAAAAJAAAAABAAAAkAAAAAEAAqACAAQAAAABAAAAFKADAAQAAAABAAAAFAAAAAAXNii1AAAACXBIWXMAABYlAAAWJQFJUiTwAAAB82lUWHRYTUw6Y29tLmFkb2JlLnhtcAAAAAAAPHg6eG1wbWV0YSB4bWxuczp4PSJhZG9iZTpuczptZXRhLyIgeDp4bXB0az0iWE1QIENvcmUgNi4wLjAiPgogICA8cmRmOlJERiB4bWxuczpyZGY9Imh0dHA6Ly93d3cudzMub3JnLzE5OTkvMDIvMjItcmRmLXN5bnRheC1ucyMiPgogICAgICA8cmRmOkRlc2NyaXB0aW9uIHJkZjphYm91dD0iIgogICAgICAgICAgICB4bWxuczp0aWZmPSJodHRwOi8vbnMuYWRvYmUuY29tL3RpZmYvMS4wLyI+CiAgICAgICAgIDx0aWZmOllSZXNvbHV0aW9uPjE0NDwvdGlmZjpZUmVzb2x1dGlvbj4KICAgICAgICAgPHRpZmY6T3JpZW50YXRpb24+MTwvdGlmZjpPcmllbnRhdGlvbj4KICAgICAgICAgPHRpZmY6WFJlc29sdXRpb24+MTQ0PC90aWZmOlhSZXNvbHV0aW9uPgogICAgICAgICA8dGlmZjpSZXNvbHV0aW9uVW5pdD4yPC90aWZmOlJlc29sdXRpb25Vbml0PgogICAgICA8L3JkZjpEZXNjcmlwdGlvbj4KICAgPC9yZGY6UkRGPgo8L3g6eG1wbWV0YT4KReh49gAAAjRJREFUOBGFlD2vMUEUx2clvoNCcW8hCqFAo1dKhEQpvsF9KrWEBh/ALbQ0KkInBI3SWyGPCCJEQliXgsTLefaca/bBWjvJzs6cOf/fnDkzOQJIjWm06/XKBEGgD8c6nU5VIWgBtQDPZPWtJE8O63a7LBgMMo/Hw0ql0jPjcY4RvmqXy4XMjUYDUwLtdhtmsxnYbDbI5/O0djqdFFKmsEiGZ9jP9gem0yn0ej2Yz+fg9XpfycimAD7DttstQTDKfr8Po9GIIg6Hw1Cr1RTgB+A72GAwgMPhQLBMJgNSXsFqtUI2myUo18pA6QJogefsPrLBX4QdCVatViklw+EQRFGEj88P2O12pEUGATmsXq+TaLPZ0AXgMRF2vMEqlQoJTSYTpNNpApvNZliv1/+BHDaZTAi2Wq1A3Ig0xmMej7+RcZjdbodUKkWAaDQK+GHjHPnImB88JrZIJAKFQgH2+z2BOczhcMiwRCIBgUAA+NN5BP6mj2DYff35gk6nA61WCzBn2JxO5wPM7/fLz4vD0E+OECfn8xl/0Gw2KbLxeAyLxQIsFgt8p75pDSO7h/HbpUWpewCike9WLpfB7XaDy+WCYrFI/slk8i0MnRRAUt46hPMI4vE4+Hw+ec7t9/44VgWigEeby+UgFArJWjUYOqhWG6x50rpcSfR6PVUfNOgEVRlTX0HhrZBKz4MZjUYWi8VoA+lc9H/VaRZYjBKrtXR8tlwumcFgeMWRbZpA9ORQWfVm8A/FsrLaxebd5wAAAABJRU5ErkJggg=="s;


    std::string messageType  = values["messageType"];
    bool        includeImage = values["includeImage"];

    if (messageType == "\"error\"") {
        toolTransport.sendResponse(std::initializer_list<MCP::Data::ContentBlock>{MCP::Data::TextContent{.text = "Error: Operation failed", .annotations = MCP::Data::Annotations{.audience = {{MCP::Data::Role::user, MCP::Data::Role::assistant}}, .priority = 1.0}}});
    }
    else if (messageType == "\"success\"") {
        toolTransport.sendResponse(std::initializer_list<MCP::Data::ContentBlock>{MCP::Data::TextContent{.text = "Operation completed successfully", .annotations = MCP::Data::Annotations{.audience = {{MCP::Data::Role::user}}, .priority = 0.7}}});
    }
    else if (messageType == "\"debug\"") {
        toolTransport.sendResponse(std::initializer_list<MCP::Data::ContentBlock>{MCP::Data::TextContent{.text = "Debug: Cache hit ratio 0.95, latency 150ms", .annotations = MCP::Data::Annotations{.audience = {{MCP::Data::Role::assistant}}, .priority = 0.3}}});
    }

    if (includeImage) {
        toolTransport.sendResponse(std::initializer_list<MCP::Data::ContentBlock>{MCP::Data::ImageContent{.data = mcpTinyImage, .mimeType = "image/png", .annotations = MCP::Data::Annotations{.audience = {{MCP::Data::Role::user}}, .priority = 0.5}}});
    }
}
