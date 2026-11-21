#ifndef THORSANVIL_NISSE_MCP_SCHEMA_H
#define THORSANVIL_NISSE_MCP_SCHEMA_H

#include "Common.h"
#include "DataTool.h"

#include <string>
#include <vector>
#include <initializer_list>

namespace ThorsAnvil::Nisse::MCP
{

class Schema;
using ListString = std::initializer_list<std::string>;
using ListType   = std::initializer_list<Data::InputType>;

class Zod
{
    std::string                 name;
    Data::InputType             type;
    std::string                 descript;
    std::vector<std::string>    enumVal;
    Data::OptPODValue           def;
    std::string                 xMCPH;
    OptBool                     req;
    OptLong                     min;
    OptLong                     max;
    Data::InputTypes            anyOfX;
    Data::OptInputType          itemsX;

    friend class Schema;
    public:
        Zod(std::string name, Data::InputType type)
            : name{std::move(name)}
            , type{type}
        {}
        Zod& description(std::string d)         {descript = std::move(d);   return *this;}
        Zod& enumValues(ListString v)           {enumVal = std::move(v);    return *this;}
        template<typename T>
        Zod& setDefault(T d)                    {def = std::move(d);        return *this;}
        Zod& httpXMCPHeader(std::string h)      {xMCPH = std::move(h);      return *this;}
        Zod& required()                         {req = true;                return *this;}
        Zod& setMin(long m)                     {min = m;                   return *this;}
        Zod& setMax(long m)                     {max = m;                   return *this;}
        Zod& setRange(long m1, long m2)         {min = m1;max = m2;         return *this;}
        Zod& anyOf(Data::ListInputType t)       {anyOfX = t;                return *this;}
        Zod& items(Data::InputType t)           {itemsX = t;                return *this;}
};
class Schema
{
    std::string             schemaUrl;              //   = "https://json-schema.org/draft/2020-12/schema";
    Data::OptInputType      type;
    OptBool                 additionalProperties;
    Strings                 required;
    Data::Properties        properties;
    public:
        Schema(std::string s = "", Data::OptInputType type = {});
        Schema(Data::OptInputType type);
        Schema&     schema(std::string s, Data::OptInputType type = {});
        Schema&     schema(Data::OptInputType type = {});
        Schema&     allowAdditionalProperties(bool v);
        Schema&     addPropert(Zod const& z);

        operator Data::InputSchema() const;
        operator Data::OutputSchema() const;
};

}

#endif
