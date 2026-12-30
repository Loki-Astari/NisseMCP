#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_TRIGGER_MULTI_STEP_ELICIT_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_TRIGGER_MULTI_STEP_ELICIT_H

#include "NisseMCP/ServerTypeTool.h"

#include <string>

namespace MCP = ThorsAnvil::Nisse::MCP;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/trigger-multi-step-elicitation.ts
class ToolTriggerMultiStepElicit: public MCP::ServerType::Tool
{
    void askForName(MCP::ServerType::ServerToolTransport& toolTransport, std::string const& message) const;
    void askForColor(MCP::ServerType::ServerToolTransport& toolTransport, std::string const& userName) const;
    void stopped(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::ElicitResultAction action, std::string const& step) const;

    bool handleName(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::ElicitResult const& form) const;
    bool handleColor(MCP::ServerType::ServerToolTransport& toolTransport, std::string const& userName, MCP::Data::ElicitResult const& form) const;

    public:
        ToolTriggerMultiStepElicit();
        virtual void call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& input) override;
};

#endif
