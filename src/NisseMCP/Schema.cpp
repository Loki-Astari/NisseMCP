#include "Schema.h"

using namespace ThorsAnvil::Nisse::MCP;

Schema::Schema(std::string s, Data::OptInputType type)
    : schemaUrl{std::move(s)}
    , type{type}
{}
Schema::Schema(Data::OptInputType type)
    : type{type}
{}

Schema& Schema::schema(std::string s, Data::OptInputType t)    {schemaUrl.swap(s); type = t;   return *this;}
Schema& Schema::schema(Data::OptInputType t)                   {type = t;                      return *this;}
Schema& Schema::allowAdditionalProperties(bool v)                   {additionalProperties=v;        return *this;}
Schema& Schema::addPropert(Zod const& z)
{
    Data::Property& prop = properties[z.name];
    prop.type = z.type;
    prop.defaultValue = z.def;
    prop.minimum = z.min;
    prop.maximum = z.max;
    if (z.itemsX.has_value()) {
        prop.items = Data::SubProperty{.type = z.itemsX.value()};
    }
    if (!z.descript.empty()) {
        prop.description = z.descript;
    }
    if (!z.enumVal.empty()) {
        prop.enumNames = z.enumVal;
    }
    if (!z.xMCPH.empty()) {
        prop.xMCPHeader = z.xMCPH;
    }
    if (!z.anyOfX.empty()) {
        prop.anyOf = Data::SubProperties{};
        std::transform(std::begin(z.anyOfX), std::end(z.anyOfX), std::back_inserter(prop.anyOf.value()), [](Data::InputType t){return Data::SubProperty{.type = t};});
    }
    if (z.req.value_or(false)) {
        required.emplace_back(z.name);
    }
    return *this;
}

Schema::operator Data::InputSchema() const
{
    return {
            .schema                 = schemaUrl == ""    ? OptString{} : std::move(schemaUrl),
            .type                   = Data::InputType::Object,
            .properties             = properties.empty() ? Data::Properties{} : std::move(properties),
            .required               = required.empty()   ? OptStrings{} : std::move(required),
            .additionalProperties   = std::move(additionalProperties)
           };
}

Schema::operator Data::OutputSchema() const
{
    return {
            .schema                 = schemaUrl == ""    ? OptString{} : std::move(schemaUrl),
            .type                   = type,
            .properties             = properties.empty() ? Data::Properties{} : std::move(properties),
            .required               = required.empty()   ? OptStrings{} : std::move(required),
            .additionalProperties   = std::move(additionalProperties)
           };
}
