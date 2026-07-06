#include "vshlang/vshlang.h"
#include "vshlang/vshrandom.h"
#include "vshlang/vshphoeme.h"
#include "vshlang/vshfile.h"
#include "vshlang/vshconcept.h"

#include "vshlog/vshlog.h"
#include <vector>

int main()
{
	std::optional<std::uint32_t> seedOp;
	
	std::uint32_t seed = vshlang::vshrandom::resolve_seed(seedOp);
	std::mt19937 gen(seed);
	std::cout << "Seed: " << seed << "\n";

	std::vector<vshlang::Languages> total_languages = vshlang::load_languages();

	std::vector<vshlang::Concept> concepts1 = vshlang::load_concepts();
	


	for (size_t i = 0; i < total_languages.size(); i++)
	{
		vshlang::generate_vocabulary(total_languages[i],concepts1,gen);
	}

	vshlang::save_vocabulary(total_languages, "resultado.json");

	
	for (size_t i = 0; i < total_languages.size(); i++)
	{
		std::cout << "\n=== " << total_languages[i].id << " ===\n";

		for (auto& [concept_id, words] : total_languages[i].vocabulary)
		{
			std::cout << "  " << concept_id << ": ";
			for (size_t t = 0; t < words.size(); t++)
			{
				std::cout << words[t];
				if (t < words.size() - 1) std::cout << ", ";
			}
			std::cout << "\n";

		}
	}
	

	/*
	std::cout << "IDIOMA troll -> " << "\n";
	for (int i = 0; i < 30; i++)
	{
		
		std::string wordgenerated = vshlang::generate_word(total_languages[0].patterns, total_languages[0].syllabe_range, total_languages[0].consonants, total_languages[0].vowels, gen,total_languages[0].words_generated);
		std::cout << wordgenerated << "\n";
	}

	std::unordered_map<std::string, int> conteo;
	for (int n = 0; n < 1000; n++)
	{
		auto p = vshlang::randomPhoeme(total_languages[0].vowels, gen);
		conteo[p.symbol]++;
	}
	for (auto& [symbol, count] : conteo)
		std::cout << symbol << ": " << count << "\n";

	*/

	return 0;
}
