#ifndef THORSANVIL_NISSE_MCP_RESOURCE_INTERFACE_H
#define THORSANVIL_NISSE_MCP_RESOURCE_INTERFACE_H

#include "NisseMCPConfig.h"
#include "ActionResource.h"
#include "ActionCompletion.h"
#include "Reactor.h"
#include "PathChecker.h"

#include <ostream>
#include <sstream>
#include <string>
#include <string_view>
#include <type_traits>
#include <map>

namespace ThorsAnvil::Nisse::MCP::ServerType
{
class ServerResourceTransport
{
    public:
        virtual ~ServerResourceTransport()   {}
        std::ostream& getOutput(std::string_view uri, Data::ResourceContentType type);
        virtual std::ostream& getOutput(std::string_view uri, Data::ResourceContentType type, std::string_view mimeType)    = 0;
};

class SimpleServerResourceTransport: public ServerResourceTransport
{
    struct SimpleBlock
    {
        Data::ResourceContentType   type;
        std::stringstream           output;
        SimpleBlock(Data::ResourceContentType type)
            : type{type}
        {}
    };
    std::map<std::string, SimpleBlock>      streams;
    Data::TextBlobResourceContents          contents;
    public:
        using ServerResourceTransport::getOutput;
        virtual std::ostream& getOutput(std::string_view uri, Data::ResourceContentType type, std::string_view mimeType) override;
        Data::TextBlobResourceContents getContent() &&;
};
class Resource: public Data::Resource
{
    PathChecker pathChecker;
    public:
        Resource(std::string_view uriValue)
            : pathChecker{uriValue}
        {
            if (pathChecker.isTemplate()) {
                uriTemplate = uriValue;
            }
            else {
                uri = uriValue;
            }
        }
        virtual ~Resource()  {}
        virtual void getResource(ServerResourceTransport& resourceTransport, MapString const& val) const = 0;
        virtual bool hasCompletion() const {return false;}
        virtual bool complete(Data::ResourceTemplateReference const&, Data::CompleteRequestParams&, ActionTransport<Action::CompletionComplete>&)    {return false;}

        bool isTemplate()                                        const {return pathChecker.isTemplate();}
        bool matchURL(std::string_view uri, MapString& valueMap) const {return pathChecker.match(uri, valueMap);}
};
}
#endif
