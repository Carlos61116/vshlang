#pragma once
#include <fstream>
#include <string>
#include <nlohmann/json.hpp>

#include "vshphoeme.h"

namespace vshlang
{
	nlohmann::json read_json(std::string path);

	void save_vocabulary(const std::vector<vshlang::Languages>& languages, const std::string& output_path);
}