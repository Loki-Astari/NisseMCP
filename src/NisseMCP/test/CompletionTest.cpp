#include <gtest/gtest.h>
#include <variant>
#include "ActionCompletion.h"
#include "DataCompletion.h"
#include "ThorSerialize/JsonThor.h"


using namespace ThorsAnvil::Nisse::MCP;

TEST(CompletionTest, ParseCompletionRequest)
{
#ifdef __WINNT__
    GTEST_SKIP();
#endif
    ThorsLogLevelSet(9);
    std::string request(R"({"ref":{"type":"ref/prompt","name":"completable-prompt"},"argument":{"name":"department","value":"E"},"context":{"arguments":{"name":"sort","value":"top"}},"_meta":{"io.modelcontextprotocol/protocolVersion":"2026-07-28","io.modelcontextprotocol/clientInfo":{"name":"mcp-inspector","version":"2.15.0"},"io.modelcontextprotocol/clientCapabilities":{"sampling":{},"elicitation":{"form":{},"url":{}},"roots":{"listChanged":true},"tasks":{"list":{},"cancel":{},"requests":{"sampling":{"createMessage":{}},"elicitation":{"create":{}}}},"extensions":{"io.modelcontextprotocol/tasks":{},"io.modelcontextprotocol/ui":{"mimeTypes":["text/html;profile=mcp-app"],"elicitation":{}},"io.modelcontextprotocol/skills":{}}},"io.modelcontextprotocol/logLevel":"debug","progressToken":4}})");

    Data::CompleteRequestParams     input;
    bool ok = false;
    if (request >> ThorsAnvil::Serialize::jsonImporter(input)) {
        ok = true;
    }
    ASSERT_TRUE(ok);

    // {
    //      "ref":
    //      {
    //          "type":"ref/prompt",
    ASSERT_TRUE(std::holds_alternative<Data::PromptReference>(input.ref));
    Data::PromptReference& ref = std::get<Data::PromptReference>(input.ref);
    //          "name":"completable-prompt"
    EXPECT_EQ("completable-prompt", ref.name);
    //      },
    //      "argument":
    //      {
    //          "name":"department",
    ASSERT_EQ("department", input.argument.name);
    //          "value":"E"
    ASSERT_EQ("E", input.argument.value);
    //      },
    //      "context":
    ASSERT_TRUE(input.context.has_value());
    //      {
    //          "arguments":
    ASSERT_TRUE(input.context.value().arguments.has_value());
    //          {
    //              "name":"sort"
    auto findName = input.context.value().arguments.value().find("name");
    ASSERT_TRUE(findName != std::end(input.context.value().arguments.value()));
    EXPECT_EQ("sort", findName->second);
    //              "value":"top"
    auto findValue = input.context.value().arguments.value().find("value");
    ASSERT_TRUE(findValue != std::end(input.context.value().arguments.value()));
    EXPECT_EQ("top", findValue->second);
    //          }
    //      },
    //      "_meta":
    //      {
    //          "io.modelcontextprotocol/protocolVersion":"2026-07-28",
    //          "io.modelcontextprotocol/clientInfo":
    //          {
    //              "name":"mcp-inspector",
    //              "version":"2.15.0"
    //          },
    //          "io.modelcontextprotocol/clientCapabilities":
    //          {
    //              "sampling":{},
    //              "elicitation":
    //              {
    //                  "form":{},
    //                  "url":{}
    //              },
    //              "roots": {"listChanged":true},
    //              "tasks":
    //              {
    //                  "list":{},
    //                  "cancel":{},
    //                  "requests":
    //                  {
    //                      "sampling":{"createMessage":{}},
    //                      "elicitation":{"create":{}}
    //                  }
    //              },
    //              "extensions":
    //              {
    //                  "io.modelcontextprotocol/tasks":{},
    //                  "io.modelcontextprotocol/ui":
    //                  {
    //                      "mimeTypes":["text/html;profile=mcp-app"],
    //                      "elicitation":{}
    //                  },
    //                  "io.modelcontextprotocol/skills":{}
    //              }
    //          },
    //          "io.modelcontextprotocol/logLevel":"debug",
    //          "progressToken":4
    //      }
    //}

}
