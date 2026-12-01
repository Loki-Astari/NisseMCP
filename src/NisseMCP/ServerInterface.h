#ifndef THORSANVIL_NISSE_MCP_SERVER_INTERFACE_H
#define THORSANVIL_NISSE_MCP_SERVER_INTERFACE_H

#include "NisseMCPConfig.h"
#include "DataDiscovery.h"
#include "DataCommon.h"
#include "ActionPrompt.h"
#include "DataResource.h"
#include "DataTool.h"
#include "ActionCompletion.h"
#include "ServerTransport.h"
#include "PathChecker.h"

#include <string>
#include <string_view>
#include <type_traits>

namespace ThorsAnvil::Nisse::MCP::ServerType
{
class PromptActionTransport
{
    ActionTransport<Action::PromptGet>&     transport;
    Data::OptCRefResultMetaObject           responseMeta;
    Data::ResultType                        responseResultType;
    OptString                               responseDescription;
    public:
        PromptActionTransport(Data::OptCRefResultMetaObject& meta, OptStringView description, ActionTransport<Action::PromptGet>& transport)
            : transport{transport}
            , responseMeta{meta}
            , responseResultType{Data::ResultType::complete}
            , responseDescription{description}
        {}
        void meta(Data::ResultMetaObject const& meta)   {responseMeta = meta;}
        void resultType(Data::ResultType type)          {responseResultType = type;}
        void description(std::string_view str)          {responseDescription = str;}

        template<std::ranges::input_range R>
        requires std::convertible_to<std::ranges::range_value_t<R>, Data::PromptMessage>
        void sendResponse(R promptMessages)
        {
            transport.sendResponse(Data::GetPromptResult{responseMeta, responseResultType, responseDescription, promptMessages});
        }

};
class Prompt: public Data::Prompt
{
    public:
        virtual ~Prompt()   {}
        virtual void execute(Data::ArgumentValues const& arguments, PromptActionTransport& transport) const = 0;
        virtual bool hasCompletion() const {return false;}
        virtual bool complete(Data::PromptReference const&, Data::CompleteRequestParams&, ActionTransport<Action::CompletionComplete>&) {return false;}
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
