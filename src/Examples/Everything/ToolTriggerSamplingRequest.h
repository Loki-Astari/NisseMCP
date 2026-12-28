#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_TRIGGER_SAMPLING_REQUEST_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_TRIGGER_SAMPLING_REQUEST_H

#include "NisseMCP/ServerTypeTool.h"

namespace MCP = ThorsAnvil::Nisse::MCP;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/trigger-sampling-request.ts
class ToolTriggerSamplingRequest: public MCP::ServerType::Tool
{
    bool handleSample(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::CreateMessageResult const& sample) const;
    public:
        ToolTriggerSamplingRequest();
        virtual void call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& input) override;
};

#endif
