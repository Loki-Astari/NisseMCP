#include "Schema.h"

using namespace ThorsAnvil::Nisse::MCP;

Schema::Schema(std::string s, Data::OptPODType type)
    : schemaUrl{std::move(s)}
    , type{type}
{}
Schema::Schema(std::string s)
    : Schema(std::move(s), {})
{}
Schema::Schema(Data::PODType type)
    : Schema("https://json-schema.org/draft/2020-12/schema", std::move(type))
{}
Schema::Schema()
    : Schema("https://json-schema.org/draft/2020-12/schema", {})
{}

//Schema& Schema::schema(std::string s, Data::OptPODType t)      {schemaUrl.swap(s); type = t;   return *this;}
//Schema& Schema::schema(Data::PODType t)                        {type = t;                      return *this;}
Schema& Schema::allowAdditionalProperties(bool v)           {additionalProperties=v;        return *this;}
Schema& Schema::addProperty(Zod&& z)
{
    auto insert = properties.insert_or_assign(std::move(z.name), std::move(z.prop));
    if (z.required) {
        // Add the name to the required list.
        required.emplace_back(insert.first->first);
    }
    return *this;
}

Schema::operator Data::InputSchema() const
{
    return {
            .schema                 = schemaUrl == ""    ? OptString{} : std::move(schemaUrl),
            .type                   = Data::PODType::Object,
            .properties             = properties,
            .required               = required.empty()   ? OptStrings{} : std::move(required),
            .additionalProperties   = std::move(additionalProperties)
           };
}

Schema::operator Data::OutputSchema() const
{
    return {
            .schema                 = schemaUrl == ""    ? OptString{} : std::move(schemaUrl),
            .type                   = type,
            .properties             = properties,
            .required               = required.empty()   ? OptStrings{} : std::move(required),
            .additionalProperties   = std::move(additionalProperties)
           };
}
