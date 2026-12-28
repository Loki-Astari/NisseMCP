#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_TRIGGER_ELICITATION_REQUEST_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_TRIGGER_ELICITATION_REQUEST_H

#include "NisseMCP/ServerTypeTool.h"
#include "NisseMCP/Schema.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/trigger-elicitation-request.ts
class ToolTriggerElicitationRequest: public MCP::ServerType::Tool
{
    MCP::Schema schema;

    static MCP::Schema       buildSchema();
    std::vector<std::string> summarize(MCP::Data::MapPODValue const& content);

    bool handleForm(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::ElicitResult const& form);
    public:
        ToolTriggerElicitationRequest();
        virtual void call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& input) override;
};

#endif
