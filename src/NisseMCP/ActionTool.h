#ifndef THORSANVIL_NISSE_MCP_ACTION_TOOL_H
#define THORSANVIL_NISSE_MCP_ACTION_TOOL_H

#include "NisseMCPConfig.h"
#include "DataTool.h"
#include "DataInput.h"

#include <string>

namespace ThorsAnvil::Nisse::MCP::Action
{

// https://modelcontextprotocol.io/specification/2026-07-28/schema#listtoolsrequest
struct ToolList
{
    static std::string const method;
    static bool constexpr    inputRequestValid{false};
    using Request           = Data::PaginatedRequestParams;
    using Response          = Data::ListToolsResultOut;
    using ClientResponse    = Data::ListToolsResultIn;
    using List              = Data::Tool;
};

struct ToolCall
{
    static std::string const method;
    static bool constexpr    inputRequestValid{true};
    using Request           = Data::CallToolRequestParams;
    // see: https://modelcontextprotocol.io/specification/2026-07-28/schema#calltoolresultresponse
    // Note: The void here will cause anything that tries to use it to fail to compile.
    //       This will be needed when we start defining the Client to get responses from the Tool-Call.
    using Response          = Data::CallToolResultOut;  // Data::InputRequiredResult
    using ClientResponse    = Data::CallToolResultIn;   // Data::InputRequiredResult
};

}

#endif
