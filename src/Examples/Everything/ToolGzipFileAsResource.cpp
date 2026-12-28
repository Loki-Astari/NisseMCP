#include "ToolGzipFileAsResource.h"
#include "ServerIcons.h"

#include "NisseMCP/DataContent.h"
#include "NisseMCP/PODValue.h"
#include "NisseMCP/Schema.h"
#include "NisseClient/ThorGet.h"

// Boost.Iostreams triggers -Wdeprecated-copy inside its own headers
// (/opt/homebrew/include is not a system include path, so -Werror fires).
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-copy"
#if defined(__clang__)
#pragma clang diagnostic ignored "-Wdeprecated-copy-with-user-provided-copy"
#endif
#include <boost/iostreams/concepts.hpp>
#include <boost/iostreams/operations.hpp>
#include <boost/iostreams/copy.hpp>
#include <boost/iostreams/device/back_inserter.hpp>
#include <boost/iostreams/filter/gzip.hpp>
#include <boost/iostreams/filtering_stream.hpp>
#pragma GCC diagnostic pop

#include <string>
#include <string_view>
#include <format>
#include <cctype>
#include <stdexcept>

namespace MCP = ThorsAnvil::Nisse::MCP;
namespace Bio = boost::iostreams;

namespace
{
// Boost.Iostreams output filter that base64 encodes (RFC 4648) everything written through it.
// Bytes are encoded in groups of three; the final 1-2 bytes are emitted with '=' padding on close().
class Base64Encoder: public Bio::multichar_output_filter
{
    unsigned char   pending[3];
    std::size_t     count = 0;

    template<typename Sink>
    void emit(Sink& snk, std::size_t n)
    {
        static constexpr char convert[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
        unsigned v = (pending[0] << 16) | ((n > 1 ? pending[1] : 0) << 8) | (n > 2 ? pending[2] : 0);
        char out[4];
        out[0] = convert[(v >> 18) & 0x3F];
        out[1] = convert[(v >> 12) & 0x3F];
        out[2] = n > 1 ? convert[(v >> 6) & 0x3F] : '=';
        out[3] = n > 2 ? convert[v & 0x3F]        : '=';
        Bio::write(snk, out, 4);
    }
    public:
        template<typename Sink>
        std::streamsize write(Sink& snk, char const* s, std::streamsize n)
        {
            for (std::streamsize i = 0; i < n; ++i) {
                pending[count++] = static_cast<unsigned char>(s[i]);
                if (count == 3) {
                    emit(snk, 3);
                    count = 0;
                }
            }
            return n;
        }
        template<typename Sink>
        void close(Sink& snk)
        {
            if (count != 0) {
                emit(snk, count);
                count = 0;
            }
        }
};
}

// Based on: https://github.com/modelcontextprotocol/servers/blob/main/src/everything/tools/gzip-file-as-resource.ts
ToolGzipFileAsResource::ToolGzipFileAsResource(MintedData& mintedData)
    : mintedData{mintedData}
{
    name = "gzip-file-as-resource";
    title = "GZip File as Resource Tool";
    description = "Compresses a single file using gzip compression. Depending upon the selected output type, "
                  "returns either the compressed data as a gzipped resource or a resource link, "
                  "allowing it to be downloaded in a subsequent request: during the current session for a 2025-era client, "
                  "or for ten minutes at a minted URI on protocol version 2026-07-28.";
    icons = toolIcons;
    annotations =
    {
        .readOnlyHint = false,
        .destructiveHint = false,
        .idempotentHint = true,
        .openWorldHint = true,
    };
    inputSchema = MCP::Schema{}
                    .addProperty(MCP::Zod{"name", MCP::Data::PODType::String}
                                    .maxLength(255)
                                    .description("Name of the output file (at most 255 characters)")
                                    .defaultValue("README.md.gz")
                                )
                    .addProperty(MCP::Zod{"data", MCP::Data::PODType::String}
                                    .format(MCP::Data::StringFormat::Uri)
                                    .description("URL or data URI of the file content to compress")
                                    .defaultValue("https://raw.githubusercontent.com/modelcontextprotocol/servers/refs/heads/main/README.md")
                                )
                    .addProperty(MCP::Zod{"outputType", MCP::Data::PODType::String}
                                    .enumValue({"resourceLink", "resource"})
                                    .defaultValue("resourceLink")
                                    .description("How the resulting gzipped file should be returned. 'resourceLink' returns a link to a resource that can be read later, 'resource' returns a full resource object.")
                                );
}

void ToolGzipFileAsResource::call(MCP::ServerType::ServerToolTransport& toolTransport, MCP::Data::MapPODValue const& values, MCP::Data::InputResponses const& /*input*/)
{
    std::string const& name         = values["name"];
    std::string const& data         = values["data"];
    std::string const& outputType   = values["outputType"];
    std::string const  mimeType     = "application/gzip";

    ThorsAnvil::Nisse::Client::ThorGet  get{ThorsAnvil::Nisse::Client::URL{data}};
    get.addHeader("User-Agent",      "Nisse/Everything/1.0");
    get.addHeader("Accept-Encoding", "gzip;q=1.0, identity;q=0.5");
    get.addHeader("Connection",      "close");
    std::istream&                       body = get.body();

    std::string blob;
    {
        using Strings = std::vector<std::string>;
        Strings const& contentEncoding = get.getHeaders().getHeader("content-encoding");
        bool           gziped = contentEncoding.size() != 0 && contentEncoding[0] == "gzip";

        Bio::filtering_ostream encodeStream;
        if (!gziped) {
            encodeStream.push(Bio::gzip_compressor{});
        }
        encodeStream.push(Base64Encoder{});
        encodeStream.push(Bio::back_inserter(blob));
        Bio::copy(body, encodeStream);
    }

    // Return the resource or a resource link that can be used to access this resource later
    if (outputType == "resource") {
        std::string uri        = std::format("demo://resource/session/{}", name);
        toolTransport.sendResponse(
                MCP::Data::EmbeddedResource{
                    .resource = MCP::Data::TextBlobResourceContent{MCP::Data::ResourceContentType::Blob, std::move(uri), mimeType, std::move(blob)}
                }
        );
    }
    else if (outputType == "resourceLink") {
        toolTransport.sendResponse(mintedData.mintBlobResource(name, mimeType, blob));
    }
    else {
        throw std::runtime_error(std::format("Unknown outputType: {}", outputType));
    }
}
