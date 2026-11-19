#include "PromptSimple.h"
#include "ServerIcons.h"
#include "NisseMCP/JsonCommon.h"


// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/prompts/simple.ts
PromptSimple::PromptSimple()
{
    name = "simple-prompt";
    title = "Simple Prompt";
    description = "A prompt with no arguments";
    icons = promptIcons;
}

MCP::Json::PromptMessages PromptSimple::execute(MCP::Json::ArgumentValues const& /*arguments*/) const
{
    return {
                {MCP::Json::Role::user, MCP::Json::TextContent{.text = "This is a simple prompt without arguments."}}
           };
}
