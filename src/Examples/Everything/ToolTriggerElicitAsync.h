#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_TRIGGER_ELICIT_ASYNC_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_TRIGGER_ELICIT_ASYNC_H

#include "NisseMCP/ServerTypeTool.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/trigger-elicitation-request-async.ts
class ToolTriggerElicitAsync: public MCP::ServerType::Tool
{
    void askForForm(MCP::ServerType::ServerToolTransport& toolTransport) const;
    bool handleForm(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::ElicitResult const& form) const;

    public:
        ToolTriggerElicitAsync();
        virtual void call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& input) override;
};

#endif
