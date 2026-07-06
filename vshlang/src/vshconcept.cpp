#include "vshlang/vshconcept.h"
#include "vshlang/vshfile.h"


namespace vshlang
{
	std::vector<Concept> load_concepts()
	{
		std::vector<Concept> concepts{};
		auto json_value = vshlang::read_json("concepts");

		for (size_t i = 0; i < json_value["concepts"].size(); i++)
		{
			concepts.push_back(vshlang::Concept{ .id = json_value["concepts"][i]["id"], .es = json_value["concepts"][i]["es"], .category = json_value["concepts"][i]["category"]});
		}

		return concepts;
	}
}