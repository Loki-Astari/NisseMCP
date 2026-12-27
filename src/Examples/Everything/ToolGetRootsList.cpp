#include "ToolGetRootsList.h"
#include "Resource.h"
#include "NisseMCP/NisseMCPConfig.h"
#include "NisseMCP/PODValue.h"
#include "ServerIcons.h"
#include "Utility.h"

#include "NisseMCP/Schema.h"

#include <string>
#include <variant>

namespace MCP = ThorsAnvil::Nisse::MCP;
using namespace std::string_literals;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/get-roots-list.ts
ToolGetRootsList::ToolGetRootsList()
{
    name = "get-roots-list";
    title = "Get Roots List Tool";
    description = "Lists the current MCP roots provided by the client. Demonstrates the roots protocol capability even though this server doesn't access files. "
                  "Deprecated: Roots is deprecated as of protocol version 2026-07-28. The server asks for the roots with a multi-round-trip request on every protocol version.";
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

struct Root
{
    std::string         name;
    std::string         uri;
};
using Roots = std::vector<Root>;
struct RootInfo
{
    Roots   roots;
};
void ToolGetRootsList::call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& /*values*/, MCP::Data::InputResponses const& /*input*/)
{
    const RootInfo  answer; // TODO Get Roots

    // First round: ask the client for its roots
    // TODO: Need to InputRequired protocol not implemented
#if 0
    if (answer.kind !== "roots") {
        return inputRequired({
            inputRequests: { roots: inputRequired.listRoots() },
        });
    }
#endif

    const Roots& currentRoots = answer.roots;

    // Respond if client supports roots but doesn't have any configured
    if (currentRoots.size() == 0) {
        toolTransport.sendResponse(MCP::Data::TextContent
            {
              .text =
                "The client supports roots but no roots are currently configured.\n\n"
                "This could mean:\n"
                "1. The client hasn't provided any roots yet\n"
                "2. The client provided an empty roots list\n"
                "3. The roots configuration is still being loaded",
            });
        return;
    }

    // Create formatted response if there is a list of roots
    std::stringstream line;
    line << "Current MCP Roots (" << currentRoots.size() << " total):\n\n";
    for (std::size_t index = 0; index < currentRoots.size(); ++index) {
        line << (index + 1) << ". " << currentRoots[index].name << "Unnamed Root\n   URI: " << currentRoots[index].uri << "\n\n";
    }
    line << "Note: This server demonstrates the roots protocol capability but doesn't actually access files. "
         << "The roots are provided by the MCP client and can be used by servers that need file system access.";

    toolTransport.sendResponse(MCP::Data::TextContent
        {
            .text = line.str()
        });
}
