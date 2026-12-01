#include <algorithm>
#include <array>
#include <cassert>
#include <charconv>
#include <cstdint>
#include <filesystem>
#include <format>
#include <fstream>
#include <functional>
#include <iostream>
#include <ratio>
#include <string>
#include <string_view>
#include <system_error>
#include <unordered_map>

#include <aoc/helpers.h>
#include <aoc/input.h>
#include <aoc/timing.h>

namespace aoc::day_1
{
	namespace detail
	{
		template<size_t Size = 3, typename Pred = std::ranges::less>
		static std::array<uint32_t, Size> part_shared(std::unordered_map<uint32_t, uint32_t> tally, Pred pred = {})
		{
			std::array<uint32_t, Size> max_elements{};

			for (std::size_t i = 0; i < Size; i++)
			{
				auto max_element = std::ranges::max_element(tally, pred, [](const auto& kvp) { return kvp.second; });
				if (max_element != tally.end())
				{
					max_elements[i] = max_element->first;
					tally.erase(max_element);
				}
			}

			return max_elements;
		}
	}

	template<size_t Size = 3>
	static std::array<uint32_t, Size> part_one(const std::unordered_map<uint32_t, uint32_t>& tally)
	{
		return detail::part_shared(tally);
	}

	template<size_t Size = 3>
	static std::array<uint32_t, Size> part_two(const std::unordered_map<uint32_t, uint32_t>& tally)
	{
		return detail::part_shared(tally, std::ranges::greater{});
	}

	static std::unordered_map<uint32_t, uint32_t> get_input(const std::filesystem::path& input_file)
	{
		std::unordered_map<uint32_t, uint32_t> tally{};

		std::ifstream file = skip_utf8_bom(std::ifstream{ input_file });

		std::string line;

		while (std::getline(file, line))
		{
			const char* begin = line.data();
			const char* end = line.data() + line.size();
			uint32_t value{};

			if (auto [ptr, ec] = std::from_chars(begin, end, value); ec == std::errc{})
			{
				tally[value]++;
			}
			else
			{
				std::println(std::cerr, "Cannot parse '{}': {}", line, std::make_error_code(ec).message());
			}
		}

		return tally;
	}

	static void example()
	{
		const std::filesystem::path input_file = find_input("example.txt");

		auto scope = aoc::scope<std::milli>("Day 1 (example)");
		const auto tally = timed("Input parsing", 
		  [&] { return get_input(input_file); }, 
		  [](const auto& result) { return std::format("found {} ids", result.size()); }
		);

		auto to_result = [](const auto& array) { return std::ranges::fold_left(array, 1, std::multiplies{}); };
		auto print = [&](const auto& result) { return std::format("intermediate: {}, result: {}", result, to_result(result)); };

		const auto part_one_result = timed("Part one", [&] { return part_one(tally); }, print);
		assert(to_result(part_one_result) == 186276);

		const auto part_two_result = timed("Part two", [&] { return part_two(tally); }, print);
		assert(to_result(part_two_result) == 193050);
	}
	
	static void real()
	{
		const std::filesystem::path input_file = find_input("input.txt");

		auto scope = aoc::scope<std::milli>("Day 1");
		const auto tally = timed("Input parsing", 
			[&] { return get_input(input_file); }, 
			[](const auto& result) { return std::format("found {} ids", result.size()); }
		);

		auto to_result = [](const auto& array) { return std::ranges::fold_left(array, 1, std::multiplies{}); };
		auto print = [&](const auto& result) { return std::format("intermediate: {}, result: {}", result, to_result(result)); };

		timed("Part one", [&] { return part_one(tally); }, print);

		timed("Part two", [&] { return part_two(tally); }, print);
	}
}

int main()
{
	aoc::day_1::example();
	aoc::day_1::real();
}