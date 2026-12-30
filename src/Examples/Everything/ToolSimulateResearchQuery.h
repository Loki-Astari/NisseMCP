#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_SIMULATE_RESEARCH_QUERY_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_SIMULATE_RESEARCH_QUERY_H

#include "NisseMCP/ServerTypeTool.h"
#include "NisseMCP/Schema.h"

#include <string>

namespace MCP = ThorsAnvil::Nisse::MCP;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/simulate-research-query.ts
class ToolSimulateResearchQuery: public MCP::ServerType::Tool
{
    static MCP::Data::ValueOptions  getInterpretationsForTopic(std::string const& topic);
    static MCP::Schema              buildClarificationSchema(std::string const& topic);
    static MCP::OptString           clarificationFrom(MCP::Data::InputResponses const& input, std::string const& topic);
    static std::string              generateResearchReport(std::string const& topic, MCP::OptString const& clarification);

    public:
        ToolSimulateResearchQuery();
        virtual void call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& input) override;
};

#endif
