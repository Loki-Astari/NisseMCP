#ifndef THORSANVIL_NISSE_MCP_SERVER_INTERFACE_H
#define THORSANVIL_NISSE_MCP_SERVER_INTERFACE_H

#include "NisseMCPConfig.h"
#include "DataDiscovery.h"
#include "DataPrompt.h"
#include "DataResource.h"
#include "DataTool.h"
#include "ActionCompletion.h"
#include "ServerTransport.h"
#include "PathChecker.h"

#include <string>
#include <string_view>

namespace ThorsAnvil::Nisse::MCP::ServerType
{
class Prompt: public Data::Prompt
{
    public:
        virtual ~Prompt()   {}
        virtual Data::PromptMessages execute(Data::ArgumentValues const& arguments) const = 0;
        virtual bool                 hasCompletion() const {return false;}
        virtual bool                 complete(Data::PromptReference const&, Data::CompleteRequestParams&, ActionTransport<Action::CompletionComplete>&) {return false;}
};

class Tool: public Data::Tool
{
        static const Data::MapJSONObject    defaultArguments;
    public:
        virtual ~Tool()     {}
        virtual void call(ServerToolTransport& toolTransport, Data::MapPODValue const& values) = 0;
        bool validateArguments(ServerToolTransport& toolTransport, Data::MapPODValue& values) const;
    private:
        bool validateType(ServerToolTransport& toolTransport, std::string const& argumentName, Data::PODValue const& argumentValue, Data::Property const& property) const;
        bool validateNull(ServerToolTransport& toolTransport, std::string const& argumentName, Data::Property const& property) const;
        bool validateBool(ServerToolTransport& toolTransport, std::string const& argumentName, bool const& value, Data::Property const& property) const;
        bool validateString(ServerToolTransport& toolTransport, std::string const& argumentName, std::string const& value, Data::Property const& property) const;
        bool validateInteger(ServerToolTransport& toolTransport, std::string const& argumentName, long const& value, Data::Property const& property) const;
        bool validateNumber(ServerToolTransport& toolTransport, std::string const& argumentName, double const& value, Data::Property const& property) const;
        bool validateObject(ServerToolTransport& toolTransport, std::string const& argumentName, Data::JSONObject const& value, Data::Property const& property) const;
        bool validateArray(ServerToolTransport& toolTransport, std::string const& argumentName, Data::JSONObject const& value, Data::Property const& property) const;

        bool validateURI(ServerToolTransport& toolTransport, std::string const& argumentName, std::string const& value) const;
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
