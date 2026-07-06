#pragma once
#include "vshconcept.h"
#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <unordered_set>
#include <unordered_map>
#include <nlohmann/json.hpp>

namespace vshlang

{
	struct WeightedPhoneme
	{
		std::string symbol;
		int weight;
	};

	struct SyllableRange
	{
		int min;
		int max;
	};

	struct SynonymConfig
	{
		int max_synonyms;
		std::vector<float> chances;
	};


	struct Languages
	{
		std::string id;
		std::vector<vshlang::WeightedPhoneme> vowels;
		std::vector<vshlang::WeightedPhoneme> consonants;
		std::vector<std::string> patterns;
		SyllableRange syllabe_range;
		std::unordered_set<std::string> words_generated;
		std::unordered_map<std::string, std::vector<std::string>> vocabulary;
		SynonymConfig synonym_range;

	};

	vshlang::WeightedPhoneme randomPhoeme(const std::vector<vshlang::WeightedPhoneme>& phoeme_list, std::mt19937& mt);

	std::string generate_word(std::vector<std::string> patterns, SyllableRange range, const std::vector<vshlang::WeightedPhoneme>& consonants, const std::vector<vshlang::WeightedPhoneme>& vowels, std::mt19937& mt, std::unordered_set<std::string>& words_generated);

	void generate_vocabulary(Languages& language, const std::vector<vshlang::Concept>& concepts, std::mt19937& gen);

	std::vector<vshlang::WeightedPhoneme> get_phoemes(nlohmann::json list, std::string type);

	std::vector<vshlang::Languages> load_languages();
}