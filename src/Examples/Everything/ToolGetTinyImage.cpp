#include "ToolGetTinyImage.h"
#include "NisseMCP/NisseMCPConfig.h"
#include "NisseMCP/PODValue.h"
#include "ServerIcons.h"
#include "Utility.h"

#include "NisseMCP/Schema.h"

#include <string>
#include <variant>

namespace MCP = ThorsAnvil::Nisse::MCP;
using namespace std::string_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/get-tiny-image.ts
ToolGetTinyImage::ToolGetTinyImage()
{
    name = "get-tiny-image";
    title = "Get Tiny Image Tool";
    description = "Returns a tiny MCP logo image.";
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

void ToolGetTinyImage::call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& /*values*/, MCP::Data::InputResponses const& /*input*/)
{
    using namespace std::string_view_literals;
    static const std::string mcpTinyImage = "iVBORw0KGgoAAAANSUhEUgAAABQAAAAUCAYAAACNiR0NAAAAeGVYSWZNTQAqAAAACAAFARIAAw"
                                            "AAAAEAAQAAARoABQAAAAEAAABKARsABQAAAAEAAABSASgAAwAAAAEAAgAAh2kABAAAAAEAAABa"
                                            "AAAAAAAAAJAAAAABAAAAkAAAAAEAAqACAAQAAAABAAAAFKADAAQAAAABAAAAFAAAAAAXNii1AA"
                                            "AACXBIWXMAABYlAAAWJQFJUiTwAAAB82lUWHRYTUw6Y29tLmFkb2JlLnhtcAAAAAAAPHg6eG1w"
                                            "bWV0YSB4bWxuczp4PSJhZG9iZTpuczptZXRhLyIgeDp4bXB0az0iWE1QIENvcmUgNi4wLjAiPg"
                                            "ogICA8cmRmOlJERiB4bWxuczpyZGY9Imh0dHA6Ly93d3cudzMub3JnLzE5OTkvMDIvMjItcmRm"
                                            "LXN5bnRheC1ucyMiPgogICAgICA8cmRmOkRlc2NyaXB0aW9uIHJkZjphYm91dD0iIgogICAgIC"
                                            "AgICAgICB4bWxuczp0aWZmPSJodHRwOi8vbnMuYWRvYmUuY29tL3RpZmYvMS4wLyI+CiAgICAg"
                                            "ICAgIDx0aWZmOllSZXNvbHV0aW9uPjE0NDwvdGlmZjpZUmVzb2x1dGlvbj4KICAgICAgICAgPH"
                                            "RpZmY6T3JpZW50YXRpb24+MTwvdGlmZjpPcmllbnRhdGlvbj4KICAgICAgICAgPHRpZmY6WFJl"
                                            "c29sdXRpb24+MTQ0PC90aWZmOlhSZXNvbHV0aW9uPgogICAgICAgICA8dGlmZjpSZXNvbHV0aW"
                                            "9uVW5pdD4yPC90aWZmOlJlc29sdXRpb25Vbml0PgogICAgICA8L3JkZjpEZXNjcmlwdGlvbj4K"
                                            "ICAgPC9yZGY6UkRGPgo8L3g6eG1wbWV0YT4KReh49gAAAjRJREFUOBGFlD2vMUEUx2clvoNCcW"
                                            "8hCqFAo1dKhEQpvsF9KrWEBh/ALbQ0KkInBI3SWyGPCCJEQliXgsTLefaca/bBWjvJzs6cOf/f"
                                            "nDkzOQJIjWm06/XKBEGgD8c6nU5VIWgBtQDPZPWtJE8O63a7LBgMMo/Hw0ql0jPjcY4RvmqXy4"
                                            "XMjUYDUwLtdhtmsxnYbDbI5/O0djqdFFKmsEiGZ9jP9gem0yn0ej2Yz+fg9XpfycimAD7Dttst"
                                            "QTDKfr8Po9GIIg6Hw1Cr1RTgB+A72GAwgMPhQLBMJgNSXsFqtUI2myUo18pA6QJogefsPrLBX4"
                                            "QdCVatViklw+EQRFGEj88P2O12pEUGATmsXq+TaLPZ0AXgMRF2vMEqlQoJTSYTpNNpApvNZliv"
                                            "1/+BHDaZTAi2Wq1A3Ig0xmMej7+RcZjdbodUKkWAaDQK+GHjHPnImB88JrZIJAKFQgH2+z2BOc"
                                            "zhcMiwRCIBgUAA+NN5BP6mj2DYff35gk6nA61WCzBn2JxO5wPM7/fLz4vD0E+OECfn8xl/0Gw2"
                                            "KbLxeAyLxQIsFgt8p75pDSO7h/HbpUWpewCike9WLpfB7XaDy+WCYrFI/slk8i0MnRRAUt46hP"
                                            "MI4vE4+Hw+ec7t9/44VgWigEeby+UgFArJWjUYOqhWG6x50rpcSfR6PVUfNOgEVRlTX0HhrZBK"
                                            "z4MZjUYWi8VoA+lc9H/VaRZYjBKrtXR8tlwumcFgeMWRbZpA9ORQWfVm8A/FsrLaxebd5wAAAA"
                                            "BJRU5ErkJggg=="s;

    //toolTransport.sendResponse({MCP::Data::TextContent{.text = std::format("Echo: {}", values["message"])}});
    toolTransport.sendResponse(std::initializer_list<MCP::Data::ContentBlock>
    {
        MCP::Data::TextContent{.text = "Here's the image you requested:"},
        MCP::Data::ImageContent{.data = mcpTinyImage, .mimeType = "image/png"},
        MCP::Data::TextContent{.text = "The image above is the MCP logo."},
    });
}
