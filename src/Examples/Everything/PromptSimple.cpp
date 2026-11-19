#include "PromptSimple.h"
#include "ServerIcons.h"
#include "NisseMCP/DataCommon.h"


// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/prompts/simple.ts
PromptSimple::PromptSimple()
{
    name = "simple-prompt";
    title = "Simple Prompt";
    description = "A prompt with no arguments";
    icons = promptIcons;
}

MCP::Data::PromptMessages PromptSimple::execute(MCP::Data::ArgumentValues const& /*arguments*/) const
{
    return {
                {MCP::Data::Role::user, MCP::Data::TextContent{.text = "This is a simple prompt without arguments."}}
           };
}
