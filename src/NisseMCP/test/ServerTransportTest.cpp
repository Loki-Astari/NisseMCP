#include <gtest/gtest.h>
#include <string>
#include "ServerTransport.h"
#include "ThorSerialize/Traits.h"

using namespace ThorsAnvil::Nisse::MCP;
using namespace std::string_view_literals;

TEST(ServerTransportTest, ResourceConstruct)
{
    SimpleServerResourceTransport        resourceTransport;

    Data::TextBlobResourceContents output = std::move(resourceTransport).getContent();

    EXPECT_EQ(0, std::size(output));
}

TEST(ServerTransportTest, ResourceOneStreamEmptyText)
{
    SimpleServerResourceTransport        resourceTransport;

    std::ostream& stream = resourceTransport.getOutput("http://path1"sv, Data::ResourceContentType::Text, "text/mytype"sv);

    Data::TextBlobResourceContents output = std::move(resourceTransport).getContent();

    ASSERT_EQ(1, std::size(output));
    EXPECT_EQ("text/mytype"sv, output[0].mimeType);
    EXPECT_EQ("http://path1"sv, output[0].uri);
    EXPECT_TRUE(output[0].text.has_value());
    EXPECT_EQ(""sv, output[0].text.value());
    EXPECT_FALSE(output[0].blob.has_value());
    EXPECT_FALSE(output[0]._meta.has_value());
}

TEST(ServerTransportTest, ResourceOneStreamEmptyTextDefaultMime)
{
    SimpleServerResourceTransport        resourceTransport;


    std::ostream& stream = resourceTransport.getOutput("http://path1"sv, Data::ResourceContentType::Text);

    Data::TextBlobResourceContents output = std::move(resourceTransport).getContent();

    ASSERT_EQ(1, std::size(output));
    EXPECT_EQ("text/plain"sv, output[0].mimeType);
    EXPECT_EQ("http://path1"sv, output[0].uri);
    EXPECT_TRUE(output[0].text.has_value());
    EXPECT_EQ(""sv, output[0].text.value());
    EXPECT_FALSE(output[0].blob.has_value());
    EXPECT_FALSE(output[0]._meta.has_value());
}

TEST(ServerTransportTest, ResourceOneStreamEmptyBlob)
{
    SimpleServerResourceTransport        resourceTransport;

    std::ostream& stream = resourceTransport.getOutput("http://path1"sv, Data::ResourceContentType::Blob, "text/mytype"sv);

    Data::TextBlobResourceContents output = std::move(resourceTransport).getContent();

    ASSERT_EQ(1, std::size(output));
    EXPECT_EQ("text/mytype"sv, output[0].mimeType);
    EXPECT_EQ("http://path1"sv, output[0].uri);
    EXPECT_TRUE(output[0].blob.has_value());
    EXPECT_EQ(""sv, output[0].blob.value());
    EXPECT_FALSE(output[0].text.has_value());
    EXPECT_FALSE(output[0]._meta.has_value());
}

TEST(ServerTransportTest, ResourceOneStreamEmptyBlobDefaultMime)
{
    SimpleServerResourceTransport        resourceTransport;


    std::ostream& stream = resourceTransport.getOutput("http://path1"sv, Data::ResourceContentType::Blob);

    Data::TextBlobResourceContents output = std::move(resourceTransport).getContent();

    ASSERT_EQ(1, std::size(output));
    EXPECT_EQ("application/octet-stream"sv, output[0].mimeType);
    EXPECT_EQ("http://path1"sv, output[0].uri);
    EXPECT_TRUE(output[0].blob.has_value());
    EXPECT_EQ(""sv, output[0].blob.value());
    EXPECT_FALSE(output[0].text.has_value());
    EXPECT_FALSE(output[0]._meta.has_value());
}

TEST(ServerTransportTest, ResourceOneStreamText)
{
    SimpleServerResourceTransport        resourceTransport;


    std::ostream& stream = resourceTransport.getOutput("http://path1"sv, Data::ResourceContentType::Text);
    stream << "Some Text\n";

    Data::TextBlobResourceContents output = std::move(resourceTransport).getContent();

    ASSERT_EQ(1, std::size(output));
    EXPECT_EQ("Some Text\n", output[0].text.value());
}

TEST(ServerTransportTest, ResourceOneStreamBlob)
{
    SimpleServerResourceTransport        resourceTransport;


    std::ostream& stream = resourceTransport.getOutput("http://path1"sv, Data::ResourceContentType::Blob);
    stream << "Some Text\n";

    Data::TextBlobResourceContents output = std::move(resourceTransport).getContent();

    ASSERT_EQ(1, std::size(output));
    EXPECT_EQ("U29tZSBUZXh0Cg==", output[0].blob.value());
}

TEST(ServerTransportTest, ResourceTwoStream)
{
    SimpleServerResourceTransport        resourceTransport;


    std::ostream& stream1 = resourceTransport.getOutput("http://path1"sv, Data::ResourceContentType::Text);
    stream1 << "Some Text For Line 1\n";
    std::ostream& stream2 = resourceTransport.getOutput("http://path2"sv, Data::ResourceContentType::Blob);
    stream2 << "Some BLOB For Line 2\n";

    Data::TextBlobResourceContents output = std::move(resourceTransport).getContent();

    ASSERT_EQ(2, std::size(output));
    EXPECT_EQ("Some Text For Line 1\n", output[0].text.value());
    EXPECT_EQ("U29tZSBCTE9CIEZvciBMaW5lIDIK", output[1].blob.value());
}

TEST(ServerTransportTest, ToolConstruct)
{
    std::stringstream                   io;
    Transport                           transport{io, io};
    ActionTransport<Action::ToolCall>   actionTransport{transport, 1};
    ServerToolTransport                 toolTransport{actionTransport};
}

TEST(ServerTransportTest, ToolOK)
{
    std::stringstream                   io;
    Transport                           transport{io, io};
    ActionTransport<Action::ToolCall>   actionTransport{transport, 1};
    ServerToolTransport                 toolTransport{actionTransport};

    EXPECT_FALSE(toolTransport.replyAreadySent());
}

TEST(ServerTransportTest, ToolNotOK)
{
    std::stringstream                   io;
    Transport                           transport{io, io};
    ActionTransport<Action::ToolCall>   actionTransport{transport, 1};
    ServerToolTransport                 toolTransport{actionTransport};

    toolTransport.sendStructuredData(12);

    EXPECT_TRUE(toolTransport.replyAreadySent());
}

TEST(ServerTransportTest, ToolContentToOutput)
{
    std::stringstream                   io;
    Transport                           transport{io, io};
    ActionTransport<Action::ToolCall>   actionTransport{transport, 1};
    ServerToolTransport                 toolTransport{actionTransport};

    toolTransport.sendContent(Data::TextContent{"Hi There 1"});
    toolTransport.sendContent(Data::TextContent{"Hi There 2"});
    toolTransport.sendContent(Data::TextContent{"Hi There 3"});
    toolTransport.sendContent(Data::TextContent{"Hi There 4"});

    EXPECT_FALSE(toolTransport.replyAreadySent());
    Data::ContentBlocks  output1 = std::move(toolTransport).getContent();
    Data::ContentBlocks  output2 = std::move(toolTransport).getContent();
    ASSERT_EQ(4, output1.size());
    ASSERT_EQ(0, output2.size());
}

TEST(ServerTransportTest, ToolContentText)
{
    std::stringstream                   io;
    Transport                           transport{io, io};
    ActionTransport<Action::ToolCall>   actionTransport{transport, 1};
    ServerToolTransport                 toolTransport{actionTransport};

    toolTransport.sendContent(Data::TextContent{"Hi There 1"});

    EXPECT_FALSE(toolTransport.replyAreadySent());
    Data::ContentBlocks  output = std::move(toolTransport).getContent();
    ASSERT_EQ(1, output.size());
    EXPECT_TRUE(std::holds_alternative<Data::TextContent>(output[0]));
}

TEST(ServerTransportTest, ToolContentImage)
{
    std::stringstream                   io;
    Transport                           transport{io, io};
    ActionTransport<Action::ToolCall>   actionTransport{transport, 1};
    ServerToolTransport                 toolTransport{actionTransport};

    toolTransport.sendContent(Data::ImageContent{"Image Data", "image/jpg"});

    EXPECT_FALSE(toolTransport.replyAreadySent());

    EXPECT_FALSE(toolTransport.replyAreadySent());
    Data::ContentBlocks  output = std::move(toolTransport).getContent();
    ASSERT_EQ(1, output.size());
    EXPECT_TRUE(std::holds_alternative<Data::ImageContent>(output[0]));
}

TEST(ServerTransportTest, ToolContentAudio)
{
    std::stringstream                   io;
    Transport                           transport{io, io};
    ActionTransport<Action::ToolCall>   actionTransport{transport, 1};
    ServerToolTransport                 toolTransport{actionTransport};

    toolTransport.sendContent(Data::AudioContent{"Audio Data", "audio/sound"});

    EXPECT_FALSE(toolTransport.replyAreadySent());

    EXPECT_FALSE(toolTransport.replyAreadySent());
    Data::ContentBlocks  output = std::move(toolTransport).getContent();
    ASSERT_EQ(1, output.size());
    EXPECT_TRUE(std::holds_alternative<Data::AudioContent>(output[0]));
}

TEST(ServerTransportTest, ToolContentResourceLink)
{
    std::stringstream                   io;
    Transport                           transport{io, io};
    ActionTransport<Action::ToolCall>   actionTransport{transport, 1};
    ServerToolTransport                 toolTransport{actionTransport};

    toolTransport.sendContent(Data::ResourceLink{{}, "Resource Data", "Resource Title", "ResourceURI", "Resource that I am testing", "resource/mime"});

    EXPECT_FALSE(toolTransport.replyAreadySent());

    EXPECT_FALSE(toolTransport.replyAreadySent());
    Data::ContentBlocks  output = std::move(toolTransport).getContent();
    ASSERT_EQ(1, output.size());
    EXPECT_TRUE(std::holds_alternative<Data::ResourceLink>(output[0]));
}

TEST(ServerTransportTest, ToolContentEmpededResource)
{
    std::stringstream                   io;
    Transport                           transport{io, io};
    ActionTransport<Action::ToolCall>   actionTransport{transport, 1};
    ServerToolTransport                 toolTransport{actionTransport};

    toolTransport.sendContent(Data::EmbeddedResource{Data::TextBlobResourceContent{"URI://text", "Mime/text", {}, "Text", {}}});
    toolTransport.sendContent(Data::EmbeddedResource{Data::TextBlobResourceContent{"URI://blob", "Mime/blob", {}, {}, "Text"}});

    EXPECT_FALSE(toolTransport.replyAreadySent());

    EXPECT_FALSE(toolTransport.replyAreadySent());
    Data::ContentBlocks  output = std::move(toolTransport).getContent();
    ASSERT_EQ(2, output.size());
    EXPECT_TRUE(std::holds_alternative<Data::EmbeddedResource>(output[0]));
    EXPECT_TRUE(std::holds_alternative<Data::EmbeddedResource>(output[1]));
}

struct TestDataSubBlock
{
    int                 top;
    int                 bottom;
};
struct TestDataBlock
{
    std::string         text;
    int                 data;
    TestDataSubBlock    sub;
};
ThorsAnvil_MakeTrait(TestDataSubBlock, top, bottom);
ThorsAnvil_MakeTrait(TestDataBlock, text,data,sub);


TEST(ServerTransportTest, ToolStructuredData)
{
    std::stringstream                   io;
    Transport                           transport{io, io};
    ActionTransport<Action::ToolCall>   actionTransport{transport, 1};
    ServerToolTransport                 toolTransport{actionTransport};

    toolTransport.sendStructuredData(TestDataBlock{"Block", 15, {1,33}});

    // Expected output
    //     {"jsonrpc":"2.0","id":1,"result":{"resultType":"complete","content":[{"type":"text","text":"{\"text\":\"Block\",\"data\":15,\"sub\":{\"top\":1,\"bottom\":33}}"}],"structuredContent":{"text":"Block","data":15,"sub":{"top":1,"bottom":33}}}}
    // Note: Can not assume the order of members of JSON. so this is chankey test.
    std::string  output = io.str();
    auto findContent = output.find(R"("content":[)");
    ASSERT_NE(std::string::npos, findContent);
    auto findText    = output.find(R"("text":"{)", findContent);
    ASSERT_NE(std::string::npos, findText);

    std::string_view  text{&output[findText], &output[findText + 76]};
    EXPECT_EQ(text, R"("text":"{\"text\":\"Block\",\"data\":15,\"sub\":{\"top\":1,\"bottom\":33}}"})"sv);

    auto findStructured = output.find(R"("structuredContent":{)");
    ASSERT_NE(std::string::npos, findStructured);

    std::string_view  str{&output[findStructured + 20], &output[findStructured + 20 + 54]};
    EXPECT_EQ(str, R"({"text":"Block","data":15,"sub":{"top":1,"bottom":33}})"sv);

    //std::cout << "DATA: " << io.str() << "\n";
}

#if 0
class ServerToolTransport
{
    ActionTransport<Data::ToolCall>&    transport;
    Data::ContentBlocks                 content;
    public:
        Data::ContentBlocks getContent() &&
        {
            return std::move(content);
        }

        void sendContent(Data::ContentBlock&& data)
        {
            content.emplace_back(std::move(data));
        }

        template<typename T>
        void sendStructuredData(T&& data)
        {
            std::stringstream  content;
            content << ThorsAnvil::Serialize::jsonExporter(data);

            transport.sendResponse(Data::CallToolResult<T>
            {
                ._meta              = {},
                .resultType         = Data::ResultType::complete,
                .content            = {Data::TextContent{std::move(content).str(), {}, {}}},
                .structuredContent  = std::move(data),
                .isError            = {}
            });
        }
};
#endif
