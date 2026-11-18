#include <gtest/gtest.h>
#include "ServerTransport.h"

using namespace ThorsAnvil::Nisse::MCP;
using namespace std::string_view_literals;

TEST(ServerTransportTest, Construct)
{
    SimpleServerResourceTransport        reader;

    Json::TextBlobResourceContents output = std::move(reader).getContent();

    EXPECT_EQ(0, std::size(output));
}

TEST(ServerTransportTest, OneStreamEmptyText)
{
    SimpleServerResourceTransport        reader;

    std::ostream& stream = reader.getOutput("http://path1"sv, Json::ResourceContentType::Text, "text/mytype"sv);

    Json::TextBlobResourceContents output = std::move(reader).getContent();

    ASSERT_EQ(1, std::size(output));
    EXPECT_EQ("text/mytype"sv, output[0].mimeType);
    EXPECT_EQ("http://path1"sv, output[0].uri);
    EXPECT_TRUE(output[0].text.has_value());
    EXPECT_EQ(""sv, output[0].text.value());
    EXPECT_FALSE(output[0].blob.has_value());
    EXPECT_FALSE(output[0]._meta.has_value());
}

TEST(ServerTransportTest, OneStreamEmptyTextDefaultMime)
{
    SimpleServerResourceTransport        reader;


    std::ostream& stream = reader.getOutput("http://path1"sv, Json::ResourceContentType::Text);

    Json::TextBlobResourceContents output = std::move(reader).getContent();

    ASSERT_EQ(1, std::size(output));
    EXPECT_EQ("text/plain"sv, output[0].mimeType);
    EXPECT_EQ("http://path1"sv, output[0].uri);
    EXPECT_TRUE(output[0].text.has_value());
    EXPECT_EQ(""sv, output[0].text.value());
    EXPECT_FALSE(output[0].blob.has_value());
    EXPECT_FALSE(output[0]._meta.has_value());
}

TEST(ServerTransportTest, OneStreamEmptyBlob)
{
    SimpleServerResourceTransport        reader;

    std::ostream& stream = reader.getOutput("http://path1"sv, Json::ResourceContentType::Blob, "text/mytype"sv);

    Json::TextBlobResourceContents output = std::move(reader).getContent();

    ASSERT_EQ(1, std::size(output));
    EXPECT_EQ("text/mytype"sv, output[0].mimeType);
    EXPECT_EQ("http://path1"sv, output[0].uri);
    EXPECT_TRUE(output[0].blob.has_value());
    EXPECT_EQ(""sv, output[0].blob.value());
    EXPECT_FALSE(output[0].text.has_value());
    EXPECT_FALSE(output[0]._meta.has_value());
}

TEST(ServerTransportTest, OneStreamEmptyBlobDefaultMime)
{
    SimpleServerResourceTransport        reader;


    std::ostream& stream = reader.getOutput("http://path1"sv, Json::ResourceContentType::Blob);

    Json::TextBlobResourceContents output = std::move(reader).getContent();

    ASSERT_EQ(1, std::size(output));
    EXPECT_EQ("application/octet-stream"sv, output[0].mimeType);
    EXPECT_EQ("http://path1"sv, output[0].uri);
    EXPECT_TRUE(output[0].blob.has_value());
    EXPECT_EQ(""sv, output[0].blob.value());
    EXPECT_FALSE(output[0].text.has_value());
    EXPECT_FALSE(output[0]._meta.has_value());
}

TEST(ServerTransportTest, OneStreamText)
{
    SimpleServerResourceTransport        reader;


    std::ostream& stream = reader.getOutput("http://path1"sv, Json::ResourceContentType::Text);
    stream << "Some Text\n";

    Json::TextBlobResourceContents output = std::move(reader).getContent();

    ASSERT_EQ(1, std::size(output));
    EXPECT_EQ("Some Text\n", output[0].text.value());
}

TEST(ServerTransportTest, OneStreamBlob)
{
    SimpleServerResourceTransport        reader;


    std::ostream& stream = reader.getOutput("http://path1"sv, Json::ResourceContentType::Blob);
    stream << "Some Text\n";

    Json::TextBlobResourceContents output = std::move(reader).getContent();

    ASSERT_EQ(1, std::size(output));
    EXPECT_EQ("U29tZSBUZXh0Cg==", output[0].blob.value());
}

TEST(ServerTransportTest, TwoStream)
{
    SimpleServerResourceTransport        reader;


    std::ostream& stream1 = reader.getOutput("http://path1"sv, Json::ResourceContentType::Text);
    stream1 << "Some Text For Line 1\n";
    std::ostream& stream2 = reader.getOutput("http://path2"sv, Json::ResourceContentType::Blob);
    stream2 << "Some BLOB For Line 2\n";

    Json::TextBlobResourceContents output = std::move(reader).getContent();

    ASSERT_EQ(2, std::size(output));
    EXPECT_EQ("Some Text For Line 1\n", output[0].text.value());
    EXPECT_EQ("U29tZSBCTE9CIEZvciBMaW5lIDIK", output[1].blob.value());
}
