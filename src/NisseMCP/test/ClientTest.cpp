#include <gtest/gtest.h>
#include "Client.h"
#include "Common.h"
#include "JsonCommon.h"

using namespace ThorsAnvil::Nisse::MCP;
// ThorsLogLevelSet(9);

TEST(ClientTest, ConstructNoCapabilities)
{
    Client      client{ClientArgsBuilder{}.setApp("./test/data/clientDiscovery", {R"("2026-07-28")"}).addVersion(Version::v2026_07_28).build()};

    auto const& serverInfo = client.getServerInfo();

    EXPECT_FALSE(serverInfo.prompts);
    EXPECT_FALSE(serverInfo.tools);
    EXPECT_FALSE(serverInfo.resources);

    EXPECT_EQ(serverInfo.name,        "Test Server");
    EXPECT_EQ(serverInfo.title,       "Serve Test Data");
    EXPECT_EQ(serverInfo.version,     "1.2.3.4");
    EXPECT_EQ(serverInfo.description, "A server that we can test");
    EXPECT_EQ(serverInfo.websiteUrl,  "A web");
    EXPECT_EQ(serverInfo.instructions,"This is a test server dont do anything");
    EXPECT_EQ(serverInfo.ttl,          std::chrono::milliseconds{60000});

    ASSERT_EQ(serverInfo.icons.size(), 3);
    EXPECT_EQ(serverInfo.icons[0].src, "A");
    EXPECT_EQ(serverInfo.icons[1].src, "B");
    EXPECT_EQ(serverInfo.icons[2].src, "C");
    EXPECT_EQ(serverInfo.icons[0].mimeType, "a/a1");
    EXPECT_EQ(serverInfo.icons[1].mimeType, "b/b2");
    EXPECT_EQ(serverInfo.icons[2].mimeType, "c/c3");
    EXPECT_EQ(serverInfo.icons[0].theme, Json::Theme::dark);
    EXPECT_EQ(serverInfo.icons[1].theme, Json::Theme::light);
    EXPECT_EQ(serverInfo.icons[2].theme, Json::Theme::light);
    EXPECT_EQ(serverInfo.icons[0].sizes.value_or({}).size(), 3);
    EXPECT_EQ(serverInfo.icons[1].sizes.value_or({}).size(), 3);
    EXPECT_EQ(serverInfo.icons[2].sizes.value_or({}).size(), 3);
}
TEST(ClientTest, ConstructPrompt)
{
    Client      client{ClientArgsBuilder{}.setApp("./test/data/clientDiscovery", {R"("2026-07-28")", "true"}).addVersion(Version::v2026_07_28).build()};

    auto const& serverInfo = client.getServerInfo();

    EXPECT_TRUE(serverInfo.prompts);
    EXPECT_FALSE(serverInfo.tools);
    EXPECT_FALSE(serverInfo.resources);

    EXPECT_EQ(serverInfo.name,        "Test Server");
    EXPECT_EQ(serverInfo.title,       "Serve Test Data");
    EXPECT_EQ(serverInfo.version,     "1.2.3.4");
    EXPECT_EQ(serverInfo.description, "A server that we can test");
    EXPECT_EQ(serverInfo.websiteUrl,  "A web");
    EXPECT_EQ(serverInfo.instructions,"This is a test server dont do anything");
    EXPECT_EQ(serverInfo.ttl,          std::chrono::milliseconds{60000});

    ASSERT_EQ(serverInfo.icons.size(), 3);
    EXPECT_EQ(serverInfo.icons[0].src, "A");
    EXPECT_EQ(serverInfo.icons[1].src, "B");
    EXPECT_EQ(serverInfo.icons[2].src, "C");
    EXPECT_EQ(serverInfo.icons[0].mimeType, "a/a1");
    EXPECT_EQ(serverInfo.icons[1].mimeType, "b/b2");
    EXPECT_EQ(serverInfo.icons[2].mimeType, "c/c3");
    EXPECT_EQ(serverInfo.icons[0].theme, Json::Theme::dark);
    EXPECT_EQ(serverInfo.icons[1].theme, Json::Theme::light);
    EXPECT_EQ(serverInfo.icons[2].theme, Json::Theme::light);
    EXPECT_EQ(serverInfo.icons[0].sizes.value_or({}).size(), 3);
    EXPECT_EQ(serverInfo.icons[1].sizes.value_or({}).size(), 3);
    EXPECT_EQ(serverInfo.icons[2].sizes.value_or({}).size(), 3);
}
TEST(ClientTest, ConstructTool)
{
    Client      client{ClientArgsBuilder{}.setApp("./test/data/clientDiscovery", {R"("2026-07-28")", "", "true"}).addVersion(Version::v2026_07_28).build()};

    auto const& serverInfo = client.getServerInfo();

    EXPECT_FALSE(serverInfo.prompts);
    EXPECT_TRUE(serverInfo.tools);
    EXPECT_FALSE(serverInfo.resources);

    EXPECT_EQ(serverInfo.name,        "Test Server");
    EXPECT_EQ(serverInfo.title,       "Serve Test Data");
    EXPECT_EQ(serverInfo.version,     "1.2.3.4");
    EXPECT_EQ(serverInfo.description, "A server that we can test");
    EXPECT_EQ(serverInfo.websiteUrl,  "A web");
    EXPECT_EQ(serverInfo.instructions,"This is a test server dont do anything");
    EXPECT_EQ(serverInfo.ttl,          std::chrono::milliseconds{60000});

    ASSERT_EQ(serverInfo.icons.size(), 3);
    EXPECT_EQ(serverInfo.icons[0].src, "A");
    EXPECT_EQ(serverInfo.icons[1].src, "B");
    EXPECT_EQ(serverInfo.icons[2].src, "C");
    EXPECT_EQ(serverInfo.icons[0].mimeType, "a/a1");
    EXPECT_EQ(serverInfo.icons[1].mimeType, "b/b2");
    EXPECT_EQ(serverInfo.icons[2].mimeType, "c/c3");
    EXPECT_EQ(serverInfo.icons[0].theme, Json::Theme::dark);
    EXPECT_EQ(serverInfo.icons[1].theme, Json::Theme::light);
    EXPECT_EQ(serverInfo.icons[2].theme, Json::Theme::light);
    EXPECT_EQ(serverInfo.icons[0].sizes.value_or({}).size(), 3);
    EXPECT_EQ(serverInfo.icons[1].sizes.value_or({}).size(), 3);
    EXPECT_EQ(serverInfo.icons[2].sizes.value_or({}).size(), 3);
}
TEST(ClientTest, ConstructResources)
{
    Client      client{ClientArgsBuilder{}.setApp("./test/data/clientDiscovery", {R"("2026-07-28")", "false", "", "true"}).addVersion(Version::v2026_07_28).build()};

    auto const& serverInfo = client.getServerInfo();

    EXPECT_TRUE(serverInfo.prompts);
    EXPECT_FALSE(serverInfo.tools);
    EXPECT_TRUE(serverInfo.resources);

    EXPECT_EQ(serverInfo.name,        "Test Server");
    EXPECT_EQ(serverInfo.title,       "Serve Test Data");
    EXPECT_EQ(serverInfo.version,     "1.2.3.4");
    EXPECT_EQ(serverInfo.description, "A server that we can test");
    EXPECT_EQ(serverInfo.websiteUrl,  "A web");
    EXPECT_EQ(serverInfo.instructions,"This is a test server dont do anything");
    EXPECT_EQ(serverInfo.ttl,          std::chrono::milliseconds{60000});

    ASSERT_EQ(serverInfo.icons.size(), 3);
    EXPECT_EQ(serverInfo.icons[0].src, "A");
    EXPECT_EQ(serverInfo.icons[1].src, "B");
    EXPECT_EQ(serverInfo.icons[2].src, "C");
    EXPECT_EQ(serverInfo.icons[0].mimeType, "a/a1");
    EXPECT_EQ(serverInfo.icons[1].mimeType, "b/b2");
    EXPECT_EQ(serverInfo.icons[2].mimeType, "c/c3");
    EXPECT_EQ(serverInfo.icons[0].theme, Json::Theme::dark);
    EXPECT_EQ(serverInfo.icons[1].theme, Json::Theme::light);
    EXPECT_EQ(serverInfo.icons[2].theme, Json::Theme::light);
    EXPECT_EQ(serverInfo.icons[0].sizes.value_or({}).size(), 3);
    EXPECT_EQ(serverInfo.icons[1].sizes.value_or({}).size(), 3);
    EXPECT_EQ(serverInfo.icons[2].sizes.value_or({}).size(), 3);
}
TEST(ClientTest, ConstructPromptTool)
{
    Client      client{ClientArgsBuilder{}.setApp("./test/data/clientDiscovery", {R"("2026-07-28")", "true", "true"}).addVersion(Version::v2026_07_28).build()};

    auto const& serverInfo = client.getServerInfo();

    EXPECT_TRUE(serverInfo.prompts);
    EXPECT_TRUE(serverInfo.tools);
    EXPECT_FALSE(serverInfo.resources);

    EXPECT_EQ(serverInfo.name,        "Test Server");
    EXPECT_EQ(serverInfo.title,       "Serve Test Data");
    EXPECT_EQ(serverInfo.version,     "1.2.3.4");
    EXPECT_EQ(serverInfo.description, "A server that we can test");
    EXPECT_EQ(serverInfo.websiteUrl,  "A web");
    EXPECT_EQ(serverInfo.instructions,"This is a test server dont do anything");
    EXPECT_EQ(serverInfo.ttl,          std::chrono::milliseconds{60000});

    ASSERT_EQ(serverInfo.icons.size(), 3);
    EXPECT_EQ(serverInfo.icons[0].src, "A");
    EXPECT_EQ(serverInfo.icons[1].src, "B");
    EXPECT_EQ(serverInfo.icons[2].src, "C");
    EXPECT_EQ(serverInfo.icons[0].mimeType, "a/a1");
    EXPECT_EQ(serverInfo.icons[1].mimeType, "b/b2");
    EXPECT_EQ(serverInfo.icons[2].mimeType, "c/c3");
    EXPECT_EQ(serverInfo.icons[0].theme, Json::Theme::dark);
    EXPECT_EQ(serverInfo.icons[1].theme, Json::Theme::light);
    EXPECT_EQ(serverInfo.icons[2].theme, Json::Theme::light);
    EXPECT_EQ(serverInfo.icons[0].sizes.value_or({}).size(), 3);
    EXPECT_EQ(serverInfo.icons[1].sizes.value_or({}).size(), 3);
    EXPECT_EQ(serverInfo.icons[2].sizes.value_or({}).size(), 3);
}
TEST(ClientTest, ConstructPromptResource)
{
    Client      client{ClientArgsBuilder{}.setApp("./test/data/clientDiscovery", {R"("2026-07-28")", "true", "", "true"}).addVersion(Version::v2026_07_28).build()};

    auto const& serverInfo = client.getServerInfo();

    EXPECT_TRUE(serverInfo.prompts);
    EXPECT_FALSE(serverInfo.tools);
    EXPECT_TRUE(serverInfo.resources);

    EXPECT_EQ(serverInfo.name,        "Test Server");
    EXPECT_EQ(serverInfo.title,       "Serve Test Data");
    EXPECT_EQ(serverInfo.version,     "1.2.3.4");
    EXPECT_EQ(serverInfo.description, "A server that we can test");
    EXPECT_EQ(serverInfo.websiteUrl,  "A web");
    EXPECT_EQ(serverInfo.instructions,"This is a test server dont do anything");
    EXPECT_EQ(serverInfo.ttl,          std::chrono::milliseconds{60000});

    ASSERT_EQ(serverInfo.icons.size(), 3);
    EXPECT_EQ(serverInfo.icons[0].src, "A");
    EXPECT_EQ(serverInfo.icons[1].src, "B");
    EXPECT_EQ(serverInfo.icons[2].src, "C");
    EXPECT_EQ(serverInfo.icons[0].mimeType, "a/a1");
    EXPECT_EQ(serverInfo.icons[1].mimeType, "b/b2");
    EXPECT_EQ(serverInfo.icons[2].mimeType, "c/c3");
    EXPECT_EQ(serverInfo.icons[0].theme, Json::Theme::dark);
    EXPECT_EQ(serverInfo.icons[1].theme, Json::Theme::light);
    EXPECT_EQ(serverInfo.icons[2].theme, Json::Theme::light);
    EXPECT_EQ(serverInfo.icons[0].sizes.value_or({}).size(), 3);
    EXPECT_EQ(serverInfo.icons[1].sizes.value_or({}).size(), 3);
    EXPECT_EQ(serverInfo.icons[2].sizes.value_or({}).size(), 3);
}
TEST(ClientTest, ConstructToolResource)
{
    Client      client{ClientArgsBuilder{}.setApp("./test/data/clientDiscovery", {R"("2026-07-28")", "false", "true", "true"}).addVersion(Version::v2026_07_28).build()};

    auto const& serverInfo = client.getServerInfo();

    EXPECT_TRUE(serverInfo.prompts);
    EXPECT_TRUE(serverInfo.tools);
    EXPECT_TRUE(serverInfo.resources);

    EXPECT_EQ(serverInfo.name,        "Test Server");
    EXPECT_EQ(serverInfo.title,       "Serve Test Data");
    EXPECT_EQ(serverInfo.version,     "1.2.3.4");
    EXPECT_EQ(serverInfo.description, "A server that we can test");
    EXPECT_EQ(serverInfo.websiteUrl,  "A web");
    EXPECT_EQ(serverInfo.instructions,"This is a test server dont do anything");
    EXPECT_EQ(serverInfo.ttl,          std::chrono::milliseconds{60000});

    ASSERT_EQ(serverInfo.icons.size(), 3);
    EXPECT_EQ(serverInfo.icons[0].src, "A");
    EXPECT_EQ(serverInfo.icons[1].src, "B");
    EXPECT_EQ(serverInfo.icons[2].src, "C");
    EXPECT_EQ(serverInfo.icons[0].mimeType, "a/a1");
    EXPECT_EQ(serverInfo.icons[1].mimeType, "b/b2");
    EXPECT_EQ(serverInfo.icons[2].mimeType, "c/c3");
    EXPECT_EQ(serverInfo.icons[0].theme, Json::Theme::dark);
    EXPECT_EQ(serverInfo.icons[1].theme, Json::Theme::light);
    EXPECT_EQ(serverInfo.icons[2].theme, Json::Theme::light);
    EXPECT_EQ(serverInfo.icons[0].sizes.value_or({}).size(), 3);
    EXPECT_EQ(serverInfo.icons[1].sizes.value_or({}).size(), 3);
    EXPECT_EQ(serverInfo.icons[2].sizes.value_or({}).size(), 3);
}
TEST(ClientTest, ConstructAllCap)
{
    Client      client{ClientArgsBuilder{}.setApp("./test/data/clientDiscovery", {R"("2026-07-28")", "true", "true", "true"}).addVersion(Version::v2026_07_28).build()};

    auto const& serverInfo = client.getServerInfo();

    EXPECT_TRUE(serverInfo.prompts);
    EXPECT_TRUE(serverInfo.tools);
    EXPECT_TRUE(serverInfo.resources);

    EXPECT_EQ(serverInfo.name,        "Test Server");
    EXPECT_EQ(serverInfo.title,       "Serve Test Data");
    EXPECT_EQ(serverInfo.version,     "1.2.3.4");
    EXPECT_EQ(serverInfo.description, "A server that we can test");
    EXPECT_EQ(serverInfo.websiteUrl,  "A web");
    EXPECT_EQ(serverInfo.instructions,"This is a test server dont do anything");
    EXPECT_EQ(serverInfo.ttl,          std::chrono::milliseconds{60000});

    ASSERT_EQ(serverInfo.icons.size(), 3);
    EXPECT_EQ(serverInfo.icons[0].src, "A");
    EXPECT_EQ(serverInfo.icons[1].src, "B");
    EXPECT_EQ(serverInfo.icons[2].src, "C");
    EXPECT_EQ(serverInfo.icons[0].mimeType, "a/a1");
    EXPECT_EQ(serverInfo.icons[1].mimeType, "b/b2");
    EXPECT_EQ(serverInfo.icons[2].mimeType, "c/c3");
    EXPECT_EQ(serverInfo.icons[0].theme, Json::Theme::dark);
    EXPECT_EQ(serverInfo.icons[1].theme, Json::Theme::light);
    EXPECT_EQ(serverInfo.icons[2].theme, Json::Theme::light);
    EXPECT_EQ(serverInfo.icons[0].sizes.value_or({}).size(), 3);
    EXPECT_EQ(serverInfo.icons[1].sizes.value_or({}).size(), 3);
    EXPECT_EQ(serverInfo.icons[2].sizes.value_or({}).size(), 3);
}

TEST(ClientTest, IncompatableVersion)
{
    auto action = [](){
        Client      client{ClientArgsBuilder{}.setApp("./test/data/clientDiscovery", {R"("2026-07-28")", "", "", ""}).addVersion(Version::v2024_11_05).build()};
    };
    EXPECT_THROW(action(), std::runtime_error);
}

TEST(ClientTest, FindVersionInOptions)
{
    Client      client{ClientArgsBuilder{}.setApp("./test/data/clientDiscovery", {R"("2026-07-28", "2025-06-18", "2024-11-05")", "true", "true", "true"}).addVersion(Version::v2024_11_05).build()};

    EXPECT_EQ(Version::v2024_11_05, client.getProtocolVersion());
}
TEST(ClientTest, FindVersionBestVersion)
{
    Client      client{ClientArgsBuilder{}.setApp("./test/data/clientDiscovery", {R"("2026-07-28", "2025-06-18", "2024-11-05")", "true", "true", "true"}).addVersion({Version::v2025_06_18, Version::v2024_11_05}).build()};

    EXPECT_EQ(Version::v2025_06_18, client.getProtocolVersion());
}
TEST(ClientTest, FindVersionBestVersionUnsortedOptions)
{
    Client      client{ClientArgsBuilder{}.setApp("./test/data/clientDiscovery", {R"("2026-07-28", "2025-06-18", "2024-11-05")", "true", "true", "true"}).addVersion({Version::v2024_11_05, Version::v2025_06_18}).build()};

    EXPECT_EQ(Version::v2025_06_18, client.getProtocolVersion());
}
TEST(ClientTest, ResultTypeNotComplete)
{
    auto action = [](){
        Client      client{ClientArgsBuilder{}.setApp("./test/data/clientDiscovery", {R"("2025-06-18")", "", "", "", "input_required"}).addVersion(Version::v2025_06_18).build()};
    };
    EXPECT_THROW(action(), std::runtime_error);
}
TEST(ClientTest, CacheScopePrivate)
{
    Client      client{ClientArgsBuilder{}.setApp("./test/data/clientDiscovery", {R"("2025-06-18")", "", "", "", "", "private"}).addVersion(Version::v2025_06_18).build()};
}

TEST(ClientTest, ConstructCheckPromptInfo)
{
    Client      client{ClientArgsBuilder{}.setApp("./test/data/clientDiscovery", {R"("2026-07-28")", "true", "", ""}).addVersion(Version::v2026_07_28).build()};

    auto const& prompts = client.getPrompts();

    ASSERT_EQ(3, prompts.size());
    EXPECT_EQ("P1", prompts[0].name);
    EXPECT_EQ("P1-Title", prompts[0].title);
    EXPECT_EQ("P1-Description", prompts[0].description);

    EXPECT_EQ("P3", prompts[2].name);
    EXPECT_EQ("P3-Title", prompts[2].title);
    EXPECT_EQ("P3-Description", prompts[2].description);
}

TEST(ClientTest, ConstructCheckPromptInfoWithCursor)
{
    ThorsLogLevelSet(9);
    Client      client{ClientArgsBuilder{}.setApp("./test/data/clientDiscovery", {R"("2026-07-28")", "true", "", "", "", "", "2"}).addVersion(Version::v2026_07_28).build()};

    auto const& prompts = client.getPrompts();

    ASSERT_EQ(13, prompts.size());
    EXPECT_EQ("P1", prompts[0].name);
    EXPECT_EQ("P1-Title", prompts[0].title);
    EXPECT_EQ("P1-Description", prompts[0].description);
    EXPECT_EQ("P13", prompts[12].name);
    EXPECT_EQ("P13-Title", prompts[12].title);
    EXPECT_EQ("P13-Description", prompts[12].description);
}

TEST(ClientTest, ForcedCallToGetPrompts)
{
    ThorsLogLevelSet(9);
    Client      client{ClientArgsBuilder{}.setApp("./test/data/clientDiscovery", {R"("2026-07-28")", "true", "", "", "", "", "2", "1"}).addVersion(Version::v2026_07_28).build()};

    auto const& prompts1 = client.getPrompts();

    // The "2" parameter above indicates two blocks of 5" with cursor and final block of 3 combined.
    ASSERT_EQ(13, prompts1.size());

    // The "1" parameter above indicates one blocks of 5" with cursor and final block of 3 combined.
    // In the follow up. This is a sync call so it waits for the server response.
    auto const& prompts2 = client.getPrompts(true);
    ASSERT_EQ(8, prompts1.size());
}

TEST(ClientTest, ConstructCheckToolInfo)
{
    Client      client{ClientArgsBuilder{}.setApp("./test/data/clientDiscovery", {R"("2026-07-28")", "", "true", ""}).addVersion(Version::v2026_07_28).build()};

    auto const& resource = client.getTools();

    ASSERT_EQ(3, resource.size());
    EXPECT_EQ("P1", resource[0].name);
    EXPECT_EQ("P1-Title", resource[0].title);
    EXPECT_EQ("P1-Description", resource[0].description);

    EXPECT_EQ("P3", resource[2].name);
    EXPECT_EQ("P3-Title", resource[2].title);
    EXPECT_EQ("P3-Description", resource[2].description);
}

TEST(ClientTest, ConstructCheckToolInfoWithCursor)
{
    Client      client{ClientArgsBuilder{}.setApp("./test/data/clientDiscovery", {R"("2026-07-28")", "", "true", "", "", "", "2"}).addVersion(Version::v2026_07_28).build()};

    auto const& resource = client.getTools();

    ASSERT_EQ(13, resource.size());
    EXPECT_EQ("P1", resource[0].name);
    EXPECT_EQ("P1-Title", resource[0].title);
    EXPECT_EQ("P1-Description", resource[0].description);
    EXPECT_EQ("P13", resource[12].name);
    EXPECT_EQ("P13-Title", resource[12].title);
    EXPECT_EQ("P13-Description", resource[12].description);
}

TEST(ClientTest, ForcedCallToGetTool)
{
    Client      client{ClientArgsBuilder{}.setApp("./test/data/clientDiscovery", {R"("2026-07-28")", "", "true", "", "", "", "2", "1"}).addVersion(Version::v2026_07_28).build()};

    auto const& resource1 = client.getTools();

    // The "2" parameter above indicates two blocks of 5" with cursor and final block of 3 combined.
    ASSERT_EQ(13, resource1.size());

    // The "1" parameter above indicates one blocks of 5" with cursor and final block of 3 combined.
    // In the follow up. This is a sync call so it waits for the server response.
    auto const& resource2 = client.getTools(true);
    ASSERT_EQ(8, resource2.size());
}

TEST(ClientTest, ConstructCheckResourceInfo)
{
    Client      client{ClientArgsBuilder{}.setApp("./test/data/clientDiscovery", {R"("2026-07-28")", "", "", "true"}).addVersion(Version::v2026_07_28).build()};

    auto const& resource = client.getResources();

    ASSERT_EQ(3, resource.size());
    EXPECT_EQ("P1", resource[0].name);
    EXPECT_EQ("P1-Title", resource[0].title);
    EXPECT_EQ("P1-Description", resource[0].description);

    EXPECT_EQ("P3", resource[2].name);
    EXPECT_EQ("P3-Title", resource[2].title);
    EXPECT_EQ("P3-Description", resource[2].description);
}

TEST(ClientTest, ConstructCheckResourceInfoWithCursor)
{
    ThorsLogLevelSet(9);
    Client      client{ClientArgsBuilder{}.setApp("./test/data/clientDiscovery", {R"("2026-07-28")", "", "", "true", "", "", "", "2"}).addVersion(Version::v2026_07_28).build()};

    auto const& resource = client.getResources();

    ASSERT_EQ(13, resource.size());
    EXPECT_EQ("P1", resource[0].name);
    EXPECT_EQ("P1-Title", resource[0].title);
    EXPECT_EQ("P1-Description", resource[0].description);
    EXPECT_EQ("P13", resource[12].name);
    EXPECT_EQ("P13-Title", resource[12].title);
    EXPECT_EQ("P13-Description", resource[12].description);
}

TEST(ClientTest, ForcedCallToGetResource)
{
    ThorsLogLevelSet(9);
    Client      client{ClientArgsBuilder{}.setApp("./test/data/clientDiscovery", {R"("2026-07-28")", "", "", "true", "", "", "", "2", "1"}).addVersion(Version::v2026_07_28).build()};

    auto const& resource1 = client.getResources();

    // The "2" parameter above indicates two blocks of 5" with cursor and final block of 3 combined.
    ASSERT_EQ(13, resource1.size());

    // The "1" parameter above indicates one blocks of 5" with cursor and final block of 3 combined.
    // In the follow up. This is a sync call so it waits for the server response.
    auto const& resource2 = client.getResources(true);
    ASSERT_EQ(8, resource2.size());
}

#if 0
    {
        "resultType":"complete",
        "supportedVersions":['${version}'],
        "cacheScope":"public",
        }
    }
#endif
