#include <gtest/gtest.h>

#include "MintedData.h"

#include <chrono>
#include <cstddef>
#include <iterator>
#include <stdexcept>
#include <string>

// MintedData keeps each item in two places: "minted" holds the item, "oldestFirst" holds an iterator to it.
// An iterator left behind in "oldestFirst" after its item is erased is a use after free the next time it is read.
// That does not always crash, so the tests check that the two containers match exactly.
class MintedDataTest: public ::testing::Test
{
    protected:
        static constexpr std::size_t    megaByte    = 1024 * 1024;
        static constexpr std::size_t    maxItems    = MintedData::maxMintedResources;

        MintedData  data;

        std::string mint(std::size_t size = 1)
        {
            return data.mintBlobResource("name", "text/plain", std::string(size, 'b')).uri;
        }

        void expire(std::string const& uri)
        {
            data.minted.at(uri).expiresAt -= std::chrono::hours{1};
        }

        void checkSize(std::size_t expected) const
        {
            ASSERT_EQ(expected, data.minted.size());
            ASSERT_EQ(expected, data.oldestFirst.size());

            // Compare iterators without reading through them, as a bad one can't be read safely.
            for (auto item = std::begin(data.minted); item != std::end(data.minted); ++item) {
                std::size_t count = 0;
                for (Minted::const_iterator loop: data.oldestFirst) {
                    count += (loop == item) ? 1 : 0;
                }
                EXPECT_EQ(1U, count) << item->first;
            }
        }

    private:
        using Minted = MintedData::Minted;
};

TEST_F(MintedDataTest, ReadBackMintedResource)
{
    std::string const       uri         = data.mintBlobResource("file.gz", "application/gzip", "The Data").uri;
    MintedResource const&   resource    = data.getResource(uri);

    EXPECT_EQ("file.gz",            resource.name);
    EXPECT_EQ("application/gzip",   resource.mimeType);
    EXPECT_EQ("The Data",           resource.blob);
    checkSize(1);
}

TEST_F(MintedDataTest, ReadUnknownResource)
{
    EXPECT_THROW(data.getResource("demo://resource/minted/unknown"), std::runtime_error);
}

// sweep(): An expired item must be removed from both containers.
TEST_F(MintedDataTest, ExpiredItemIsRemoved)
{
    std::string const   first   = mint();
    std::string const   second  = mint();
    std::string const   third   = mint();

    expire(second);

    EXPECT_THROW(data.getResource(second), std::runtime_error);
    EXPECT_NO_THROW(data.getResource(first));
    EXPECT_NO_THROW(data.getResource(third));
    checkSize(2);
}

// The original bug: expire an item, then mint enough that makeRoom() has to evict.
TEST_F(MintedDataTest, ExpireThenFill)
{
    mint();
    std::string const   second  = mint();
    mint();

    expire(second);

    for (std::size_t loop = 0; loop < maxItems * 2; ++loop) {
        mint();
    }
    checkSize(maxItems);
}

TEST_F(MintedDataTest, ItemLimitEvictsOldest)
{
    std::string const   first   = mint();
    std::string const   second  = mint();

    for (std::size_t loop = 2; loop < maxItems; ++loop) {
        mint();
    }
    checkSize(maxItems);
    EXPECT_NO_THROW(data.getResource(first));

    mint();
    checkSize(maxItems);
    EXPECT_THROW(data.getResource(first), std::runtime_error);
    EXPECT_NO_THROW(data.getResource(second));
}

TEST_F(MintedDataTest, ByteLimitEvictsOldest)
{
    mint(12 * megaByte);
    mint(12 * megaByte);
    std::string const   third   = mint(12 * megaByte);
    std::string const   fourth  = mint(12 * megaByte);
    std::string const   fifth   = mint(12 * megaByte);
    checkSize(5);

    // The limit is 64M: the 30M item only fits when the three oldest have gone.
    std::string const   big     = mint(30 * megaByte);
    checkSize(3);
    EXPECT_THROW(data.getResource(third), std::runtime_error);
    EXPECT_NO_THROW(data.getResource(fourth));
    EXPECT_NO_THROW(data.getResource(fifth));
    EXPECT_NO_THROW(data.getResource(big));
}

// makeRoom(): Everything is evicted, so the loop ends without the break.
TEST_F(MintedDataTest, ByteLimitEvictsEverything)
{
    std::string const   first   = mint(40 * megaByte);
    std::string const   second  = mint(40 * megaByte);
    checkSize(1);

    EXPECT_THROW(data.getResource(first), std::runtime_error);
    EXPECT_NO_THROW(data.getResource(second));

    mint();
    checkSize(2);
}

TEST_F(MintedDataTest, TooBigIsRefused)
{
    std::string const   first   = mint();

    EXPECT_THROW(mint(65 * megaByte), std::runtime_error);
    EXPECT_NO_THROW(data.getResource(first));
    checkSize(1);
}

// clearMintedResources(): Both containers must be cleared.
TEST_F(MintedDataTest, ClearThenMint)
{
    std::string const   first   = mint();

    data.clearMintedResources();
    checkSize(0);
    EXPECT_THROW(data.getResource(first), std::runtime_error);

    std::string const   second  = mint();
    checkSize(1);
    EXPECT_NO_THROW(data.getResource(second));
}
