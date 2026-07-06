	#include "vshlang/vshfile.h"
	#include <iostream>

	namespace vshlang
	{
		nlohmann::json read_json(std::string file)
		{
			std::string path = "./data/" + file + ".json";
			std::ifstream f(path);

			return nlohmann::json::parse(f);
		}

		void save_vocabulary(const std::vector<vshlang::Languages>& languages, const std::string& output_path)
		{
			nlohmann::json output;

			for (auto& idioma : languages)
			{
				for (auto& [concept_id, words] : idioma.vocabulary) {
					output[idioma.id][concept_id] = words;

				}
			}

			std::ofstream out(output_path);
			out << output.dump(2);
		}

	}