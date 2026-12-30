#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_TRIGGER_URL_ELICITATION_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_TRIGGER_URL_ELICITATION_H

#include "NisseMCP/ServerTypeTool.h"

#include <string>

namespace MCP = ThorsAnvil::Nisse::MCP;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/trigger-url-elicitation.ts
class ToolTriggerUrlElicitation: public MCP::ServerType::Tool
{
    bool handleForm(MCP::ServerType::ServerToolTransport& toolTransport, std::string const& url, MCP::Data::ElicitResult const& form) const;

    public:
        ToolTriggerUrlElicitation();
        virtual void call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& input) override;
};

#endif
