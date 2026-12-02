#include <algorithm>
#include <array>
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

	template<run_type Type>
	static void run(const std::string_view file)
	{
		const auto input_file = aoc::find_input<Type>();

		auto scope = aoc::scope<std::milli>(file);
		const auto tally = timed("Input parsing", 
		  [&] { return get_input(input_file); }, 
		  [](const auto& result) { return std::format("found {} ids", result.size()); }
		);

		auto to_result = [](const auto& array) { return std::ranges::fold_left(array, 1u, std::multiplies{}); };
		auto print = [&](const auto& result) { return std::format("result: {}", result); };
		
		assert_result<Type>(186276, timed("Part one", [&] { return to_result(part_one(tally)); }, print), "Part one failed");
		
		assert_result<Type>(193050, timed("Part two", [&] { return to_result(part_two(tally)); }, print), "Part two failed");
	}
}

int main()
{
	auto scope = aoc::scope<std::milli>("Day 1");
	try
	{
		aoc::day_1::run<aoc::run_type::example>("example");
		aoc::day_1::run<aoc::run_type::real>("input");
	}
	catch (const std::exception& ex)
	{
		std::println(std::cerr, "{}", ex.what());
	}
}