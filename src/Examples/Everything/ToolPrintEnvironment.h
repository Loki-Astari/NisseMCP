#ifndef THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_PRINT_ENVIRONMENT_H
#define THORSANVIL_NISSE_MCP_EXAMPLE_EVERYTHING_TOOL_PRINT_ENVIRONMENT_H

#include "NisseMCP/ServerTypeTool.h"

#include <string>
#include <set>
#include <map>

namespace MCP = ThorsAnvil::Nisse::MCP;

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/get-env.ts
class ToolPrintEnvironment: public MCP::ServerType::Tool
{
    static std::string const redacted;
    static std::string const includeSecretsVar;
    static std::set<std::string> const credentialSegments;
    static std::set<std::string> const truthy;

    public:
        ToolPrintEnvironment();
        virtual void call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& input) override;
    private:
        bool isCredentialName(std::string key) const;
        bool includeSecrets() const;
        std::map<std::string, std::string> maskEnv() const;

};

#endif
