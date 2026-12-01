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

void PromptSimple::execute(MCP::Data::ArgumentValues const& /*arguments*/, MCP::ServerType::PromptActionTransport& transport) const
{
    transport.sendResponse(std::initializer_list<MCP::Data::PromptMessage>
           {
                {MCP::Data::Role::user, MCP::Data::TextContent{.text = "This is a simple prompt without arguments."}}
           });
}
