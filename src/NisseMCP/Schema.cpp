#include "Schema.h"
#include "PODValue.h"

using namespace ThorsAnvil::Nisse::MCP;

Schema::Schema(std::string s)
    : schemaUrl(std::move(s))
{}
Schema::Schema()
    : schemaUrl("https://json-schema.org/draft/2020-12/schema")
{}

Schema&& Schema::allowAdditionalProperties(bool v) &&
{
    additionalProperties=v;
    return std::move(*this);
}

Schema&& Schema::addProperty(Zod&& z) &&
{
    auto insert = properties.emplace_back(std::move(z.name), std::move(z.prop));
    if (z.required) {
        // Add the name to the required list.
        required.emplace_back(insert.first);
    }
    return std::move(*this);
}

Schema&& Schema::setOutputType(Data::PODType outputType) &&
{
    type = outputType;
    return std::move(*this);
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

Schema::operator Data::RequestSchema() const
{
    return {
            .schema                 = schemaUrl == ""    ? OptString{} : std::move(schemaUrl),
            .type                   = Data::PODType::Object,
            .properties             = properties,
            .required               = required.empty()   ? OptStrings{} : std::move(required),
           };
}
