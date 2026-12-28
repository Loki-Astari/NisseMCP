#include <gtest/gtest.h>

#include "ThorGet.h"
#include <cstddef>   // nvim-auto-include
#include <string_view>   // nvim-auto-include

using namespace ThorsAnvil::Nisse::Client;

class SocketSetUp
{
#ifdef __WINNT__
    public:
        SocketSetUp()
        {
            WSADATA wsaData;
            WORD wVersionRequested = MAKEWORD(2, 2);
            int err = WSAStartup(wVersionRequested, &wsaData);
            if (err != 0) {
                printf("WSAStartup failed with error: %d\n", err);
                throw std::runtime_error("Failed to set up Sockets");
            }
        }
        ~SocketSetUp()
        {
            WSACleanup();
        }
#endif
};

TEST(GetTest, GetTraits)
{
    SocketSetUp     setup;
    ((void)setup);

    using namespace std::string_view_literals;
    ThorGet         get("https://raw.githubusercontent.com/Loki-Astari/ThorsSerializer/31ab3eb1b3d1045258674216eb7a863644934883/src/Serialize/Traits.h"sv);
    std::istream&   body = get.body();

    std::vector<std::string>    traitsDoc;
    std::string                 line;
    std::size_t                 size = 0;

    while (std::getline(body, line)) {
        size += line.size();
        traitsDoc.emplace_back(std::move(line));
    }

    EXPECT_EQ(1375, traitsDoc.size());
    EXPECT_EQ(78162, size + traitsDoc.size());
}
