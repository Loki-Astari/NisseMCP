#include "ToolPrintEnvironment.h"
#include "ServerIcons.h"

#include "NisseMCP/Schema.h"

#include <format>
#include <algorithm>
#include <sstream>

#include <stdlib.h>

namespace MCP = ThorsAnvil::Nisse::MCP;
using namespace std::string_literals;

std::string const ToolPrintEnvironment::redacted = "<redacted>";
std::string const ToolPrintEnvironment::includeSecretsVar = "GET_ENV_INCLUDE_SECRETS";
std::set<std::string> const ToolPrintEnvironment::credentialSegments = {"KEY", "TOKEN", "SECRET", "PASSWORD", "PASSWD", "CREDENTIAL", "AUTH", "COOKIE"};
std::set<std::string> const ToolPrintEnvironment::truthy = {"1", "true", "yes", "on"};


// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/get-annotated-message.ts
ToolPrintEnvironment::ToolPrintEnvironment()
{
    name = "get-env";
    title = "Print Environment Tool";
    description = std::format("{}{}{}{}{}{}",
        "Returns all environment variables, helpful for debugging MCP server configuration. ",
        "Values of credential-like names (a KEY, TOKEN, SECRET, PASSWORD, PASSWD, CREDENTIAL, AUTH or COOKIE name segment) are masked as ",
        redacted,
        " unless ",
        includeSecretsVar,
        " is set to 1 or true in the server's environment.");
    inputSchema = MCP::Schema{};
    icons = toolIcons;
    annotations =
    {
        .readOnlyHint = true,
        .destructiveHint = false,
        .idempotentHint = true,
        .openWorldHint = false,
    };
}

bool ToolPrintEnvironment::isCredentialName(std::string key) const
{
    std::transform(std::begin(key), std::end(key), std::begin(key), [](unsigned char x){return std::toupper(x);});
    for (auto const& cred: credentialSegments) {
        auto find = key.find(cred);
        if (find != std::string::npos) {
            return true;
        }
    }
    return false;
}

bool ToolPrintEnvironment::includeSecrets() const
{
    std::string  useSecret;
    char* envUseSecret = std::getenv(includeSecretsVar.c_str());
    if (envUseSecret != nullptr) {
        useSecret = envUseSecret;
    }
    std::transform(std::begin(useSecret), std::end(useSecret), std::begin(useSecret), [](unsigned char x){return std::tolower(x);});
    for (auto const& t: truthy) {
        if (useSecret == t) {
            return true;
        }
    }
    return false;
}

extern char **environ;
std::map<std::string, std::string> ToolPrintEnvironment::maskEnv() const
{
    std::map<std::string, std::string>  result;

    bool useSecrets = includeSecrets();

    char** keyIndex = environ;
    for (; (*keyIndex) != nullptr; ++keyIndex) {

        std::string key = *keyIndex;
        auto find = key.find('=');
        if (find != std::string::npos) {
            key = key.substr(0, find);
        }
        char* value = std::getenv(key.c_str());
        if (useSecrets || !isCredentialName(key)) {
            result[key] = value;
        }
    }
    return result;
}

void ToolPrintEnvironment::call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& /*values*/, MCP::Data::InputResponses const& /*input*/)
{
    std::stringstream output;
    output << ThorsAnvil::Serialize::jsonExporter(maskEnv(), ThorsAnvil::Serialize::PrinterConfig{ThorsAnvil::Serialize::OutputType::Stream});
    toolTransport.sendResponse({MCP::Data::TextContent{.text = output.str()}});
}
