#include "PromptSimple.h"
#include "ServerIcons.h"


// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/prompts/simple.ts
PromptSimple::PromptSimple()
{
    name = "simple-prompt";
    title = "Simple Prompt";
    description = "A prompt with no arguments";
    icons = promptIcons;
}

void PromptSimple::execute(MCP::ServerType::PromptActionTransport& transport, MCP::Data::ArgumentValues const& /*arguments*/) const
{
    transport.sendResponse({MCP::Data::Role::user, MCP::Data::TextContent{.text = "This is a simple prompt without arguments."}});
}
