#pragma once
#include <optional>
#include <random>

namespace vshlang
{
	namespace vshrandom
	{
		std::uint32_t resolve_seed(std::optional<std::uint32_t> seed);

		int random_in_range(int min, int max, std::mt19937& mt);

		bool roll_chance(float chance, std::mt19937& mt);
	}
}