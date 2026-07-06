#include "vshlang/vshphoeme.h"
#include "vshlang/vshrandom.h"
#include "vshlang/vshfile.h"

namespace vshlang
{
	vshlang::WeightedPhoneme randomPhoeme(const std::vector<vshlang::WeightedPhoneme>& phoeme_list, std::mt19937& mt)
	{
		std::uint16_t total_amount = 0;
		for (size_t i = 0; i < phoeme_list.size(); i++)
		{
			total_amount += phoeme_list[i].weight;
		}
		vshlang::WeightedPhoneme phoeme_final{};
		int roll = vshlang::vshrandom::random_in_range(0, total_amount - 1, mt);
		int total = 0;
		for (size_t i = 0; i < phoeme_list.size(); i++)
		{
			total += phoeme_list[i].weight;
			if (roll < total)
			{
				phoeme_final = phoeme_list[i];
				break;
			}
		}
		return phoeme_final;
	}

		std::string generate_word(std::vector<std::string> patterns, SyllableRange range, const std::vector<vshlang::WeightedPhoneme>& consonants, const std::vector<vshlang::WeightedPhoneme>& vowels, std::mt19937& mt, std::unordered_set<std::string>& words_generated)
		{
			int range_random = vshlang::vshrandom::random_in_range(range.min, range.max, mt);
			std::string wordgenerated;
			for (int i = 0; i < range_random; i++)
			{
				int pattern_index = vshlang::vshrandom::random_in_range(0, static_cast<int>(patterns.size()) - 1, mt);
			
				for (size_t t = 0; t < patterns[pattern_index].size(); t++)
				{
					if (patterns[pattern_index][t] == 'C')
					{
						wordgenerated += randomPhoeme(consonants, mt).symbol;
					}
					else
					{
						wordgenerated += randomPhoeme(vowels, mt).symbol;
					}
				} 
			
			}

			if (!words_generated.insert(wordgenerated).second)
			{
				wordgenerated = generate_word(patterns,range,consonants,vowels,mt,words_generated);
			}

			return wordgenerated;
		}

		void generate_vocabulary(Languages& language,const std::vector<vshlang::Concept>& concepts,std::mt19937& gen)
		{
			for (size_t i = 0; i < concepts.size(); i++)
			{
				std::string wordgenerated = vshlang::generate_word(language.patterns, language.syllabe_range, language.consonants, language.vowels, gen, language.words_generated);

				language.vocabulary[concepts[i].id].push_back(wordgenerated);

				for (size_t e = 0; e < language.synonym_range.chances.size(); e++)
				{
					if (vshlang::vshrandom::roll_chance(language.synonym_range.chances[e], gen))
					{
						wordgenerated = vshlang::generate_word(language.patterns, language.syllabe_range, language.consonants, language.vowels, gen, language.words_generated);
						language.vocabulary[concepts[i].id].push_back(wordgenerated);
					}
					else
					{
						break;
					}
				}

			}
		}

		std::vector<vshlang::WeightedPhoneme> get_phoemes(nlohmann::json list, std::string type)
		{
			std::vector<vshlang::WeightedPhoneme> phoeme_list;
			nlohmann::json phoneme_array = list[type];

			for (size_t i = 0; i < phoneme_array.size(); i++)
			{
				phoeme_list.push_back(vshlang::WeightedPhoneme{
					.symbol = phoneme_array[i]["phoneme"],
					.weight = phoneme_array[i]["weight"]
					});
			}

			return phoeme_list;

		}

		std::vector<vshlang::Languages> load_languages()
		{
			std::vector<vshlang::Languages> languages{};

			auto json_value = vshlang::read_json("languages");

			for (size_t i = 0; i < json_value["languages"].size(); i++)
			{
				languages.push_back(vshlang::Languages{ .id = json_value["languages"][i]["id"],.vowels = get_phoemes(json_value["languages"][i]["phonology"],"vowels"),.consonants = get_phoemes(json_value["languages"][i]["phonology"],"consonants"),.patterns = json_value["languages"][i]["phonology"]["syllable_patterns"],.syllabe_range = vshlang::SyllableRange {.min = json_value["languages"][i]["syllables_per_word"]["min"],.max = json_value["languages"][i]["syllables_per_word"]["max"]},.synonym_range = vshlang::SynonymConfig{.max_synonyms = json_value["languages"][i]["synonyms"]["max_synonyms"],.chances = json_value["languages"][i]["synonyms"]["chances"]} });
			}

			return languages;
		}

		

}