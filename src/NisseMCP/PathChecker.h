#ifndef THORSANVIL_NISSE_MCP_PATH_CHECKER_H
#define THORSANVIL_NISSE_MCP_PATH_CHECKER_H

#include "NisseMCPConfig.h"
#include "DataCommon.h"

#include <vector>
#include <string>
#include <string_view>

namespace ThorsAnvil::Nisse::MCP
{

class PathChecker
{
    std::vector<std::string>    prefix;
    std::vector<std::string>    variable;

    public:
        PathChecker(std::string_view uri);
        bool isTemplate() const;
        bool match(std::string_view uri, TemplateValueMap& valueMap) const;

    private:
        void extractQueryStringParameters(std::string_view uriIn, std::size_t find, TemplateValueMap& valueMap) const;
};

}

#endif
