#include "Serializer/Serializer.h"

#include "File/File.h"
#include "Macros/Ensure.h"
#include "Path/Path.h"

#include <nlohmann/json.hpp> 

auto SSerializer::Serialize(nlohmann::json const& fromJson, UPath const& toPath) -> b8
{
    if (Ensure(!toPath.IsEmpty(), Warning, "can't write data to empty path"))
    {
        if (Ensure(!fromJson.is_null(), Warning, "can't write null json to {0}", toPath.ToString()))
        {
            std::string const jsonString{ fromJson.dump(4) };
            UFile{ toPath }.WriteString(jsonString);
	        return true;
        }
    }

	return false;
}

auto SSerializer::Deserialize(nlohmann::json& toJson, UPath const& fromPath) -> b8
{
	if (Ensure(!fromPath.IsEmpty(), Warning, "can't read data from empty path"))
	{
	    auto const content{ UFile{ fromPath }.ReadString() };
	    if (Ensure(content.has_value(), Warning, "content is null"))
	    {
	        std::istringstream stream{ content.value() };
	        stream >> toJson;

	        return true;
	    }
	}

	return false;
}
