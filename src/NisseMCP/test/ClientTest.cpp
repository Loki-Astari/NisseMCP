#include <gtest/gtest.h>
#include "Client.h"
#include "Common.h"

using namespace ThorsAnvil::Nisse::MCP;

TEST(ClientTest, Construct)
{
    ThorsLogLevelSet(9);
    Client      client{ClientArgs{"./test/data/clientDiscovery", {R"("2026-07-28")", "true", "true", "true"}}.addSupportedVersion(Version::v2026_07_28)};
    std::cerr << "Client Running\n";
    std::cerr << "Test Done\n";
}
