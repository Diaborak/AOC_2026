#include <iostream>
#include <string>
#include <utility>
#include <fstream>
#include <algorithm>
#include <vector>
#include <filesystem>
#include <numeric>
#include <queue>
#include <ranges>
#include <regex>
#include <unordered_set>

#include <aoc/timing.h>
#include <aoc/input.h>
#include <aoc/buttons.h>

namespace aoc::day_5
{
	using buttons = std::vector<std::unique_ptr<button>>;
	
	static std::unique_ptr<button> parse_button_code(const std::string& input)
	{
		static const std::regex add_pattern{R"(\[\d\])"};
		static const std::regex multiply_pattern{R"(\[\*\d\])"};
		static const std::regex divide_pattern{R"(\[/\d\])"};
		static const std::regex exchange_pattern{R"(\[\d->\d\])"};
		static const std::regex octal_pattern{R"(\[oct\])"};
		static const std::regex backspace_pattern{R"(\[bksp\])"};
		
		if (std::regex_search(input, add_pattern))
		{
			int number{ };
			std::from_chars(input.data() + 1, input.data() + input.size() - 1, number);
			return std::make_unique<add_button>(number);
		}
		
		if (std::regex_search(input, multiply_pattern))
		{
			int number{ };
			std::from_chars(input.data() + 2, input.data() + input.size() - 1, number);
			return std::make_unique<multiply_button>(number);
		}
		
		if (std::regex_search(input, divide_pattern))
		{
			int number{ };
			std::from_chars(input.data() + 2, input.data() + input.size() - 1, number);
			return std::make_unique<divide_button>(number);
		}
		
		if (std::regex_search(input, exchange_pattern))
		{
			int from_number{ };
			int to_number{ };
			std::from_chars(input.data() + 1, input.data() + input.size() - 4, from_number);
			std::from_chars(input.data() + 4, input.data() + input.size() - 1, to_number);
			return std::make_unique<exchange_button>(from_number, to_number);
		}
		
		if (std::regex_search(input, octal_pattern))
		{
			return std::make_unique<octal_button>();
		}
		
		if (std::regex_search(input, backspace_pattern))
		{
			return std::make_unique<backspace_button>();
		}
		
		return std::make_unique<noop_button>();
	}
	
	static buttons from_file(const std::filesystem::path& input_file)
	{
		std::ifstream stream = aoc::skip_utf8_bom(std::ifstream{ input_file });
		std::string line{};
		std::getline(stream, line);
		const std::vector<std::string> button_codes = line 
			| std::views::split(' ') 
			| std::ranges::to<std::vector<std::string>>();
		
		buttons result{};
		for (const auto& button_code : button_codes)
		{
			result.push_back(parse_button_code(button_code));
		}
		return result;
	}
	
	static void press_buttons(const buttons& buttons, const int count, std::unordered_set<int>& numbers, const int result = 0)
	{
		if (numbers.contains(result))
		{
			return;
		}
		
		numbers.insert(result);
		
		if (count == 0)
		{
			return;
		}

		for (auto& button : buttons)
		{
			press_buttons(buttons, count - 1, numbers, button->press_capped(result));
		}
	}
	
	static int run_part_one(const buttons& buttons)
	{
		std::unordered_set<int> numbers;
		press_buttons(buttons, 3, numbers);
		return std::accumulate(numbers.begin(), numbers.end(), 0);
	}
	
	static int run_part_two(const buttons& buttons)
	{
		std::unordered_set<int> numbers;
		press_buttons(buttons, -1, numbers);
		return std::accumulate(numbers.begin(), numbers.end(), 0);
	}
	
	template<run_type Type>
	static void run(const std::string_view file)
	{
		auto scope = aoc::scope<std::milli>(file);

		const auto input_file = aoc::find_input<Type>();
		
		auto buttons = timed("Parse file", 
			[&] { return from_file(input_file); });
		
		aoc::assert_result<Type>(4268, timed("Part one",
				[&] { return run_part_one(buttons); },
				[](const auto& result) { return std::format("result: {}", result); }),
				"Part one failed");
		
		aoc::assert_result<Type>(35332647, timed<std::milli>("Part two",
				[&] { return run_part_two(buttons); },
				[](const auto& result) { return std::format("result: {}", result); }),
				"Part two failed");
		
	}
}

int main()
{
	auto scope = aoc::scope<std::milli>("Day 5");
	try
	{
		aoc::day_5::run<aoc::run_type::example>("example");
		aoc::day_5::run<aoc::run_type::real>("input");
	}
	catch (const std::exception& ex)
	{
		std::println(std::cerr, "{}", ex.what());
	}
}