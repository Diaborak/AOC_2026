#include <iostream>
#include <string>
#include <utility>
#include <fstream>
#include <algorithm>
#include <array>
#include <vector>
#include <filesystem>
#include <numeric>
#include <queue>
#include <ranges>

#include <aoc/timing.h>
#include <aoc/input.h>

namespace aoc::day_4
{
	constexpr std::array possible_values{'r', 'o', 'y', 'g', 'b', 'v'};
	constexpr char any = '?';
	
	class barcode_printer
	{
	public:
		explicit barcode_printer(std::vector<char> sequence) : m_sequence_(std::move(sequence)) { }
		
		[[nodiscard]] bool try_set(const int position, const char letter)
		{
			if (letter == any)
			{
				return true;
			}
			
			char& value = m_sequence_[position % m_sequence_.size()];
			if (value == any)	
			{
				value = letter;
				return true;
			}
			return value == letter;
		}

		[[nodiscard]] std::string print(const int length) const
		{
			std::string result{};
			result.reserve(length);
			
			for (int i = 0; i < length; i++)
			{
				result += m_sequence_[i % m_sequence_.size()];
			}
			return result;
		}
		
		[[nodiscard]] int size() const { return m_sequence_.size(); }
		[[nodiscard]] const std::vector<char>& sequence() const { return m_sequence_; }
	private:
		std::vector<char> m_sequence_;
	};
	
	class barcode
	{
	public:
		explicit barcode(std::string value) : m_value_(value.begin(), value.end()) { }

		int size() const { return m_value_.size(); }
		const std::vector<char>& value() const { return m_value_; }
		std::string print() const { return std::string(m_value_.begin(), m_value_.end()); }
	private:
		std::vector<char> m_value_;
	};

	static std::vector<barcode> from_file(const std::filesystem::path& input_file)
	{
		std::ifstream stream = skip_utf8_bom(std::ifstream{ input_file });
		std::string line{};
		std::vector<barcode> barcodes;
		while (std::getline(stream, line))
		{
			barcodes.emplace_back(line);
		}
		return barcodes;
	}
	
	static std::optional<barcode_printer> try_build_printer(const barcode& barcode, const size_t length)
	{
		barcode_printer printer{ std::vector(length, any) };

		for (const std::vector<char>& letters = barcode.value(); 
			const auto [position, letter] : letters | std::views::enumerate)
		{
			if (!printer.try_set(position, letter))
			{
				return {};
			}
          }

		return printer;
	}

	static int shortest_printer_length(const barcode& barcode)
	{
		for (int length = 1; length <= barcode.size(); length++)
		{
			if (const auto printer = try_build_printer(barcode, length))
			{
				return printer->size();
			}
		}
		
		return 0;
	}
	
	static int run_part_one(const std::vector<barcode>& barcodes)
	{
		return std::accumulate(barcodes.begin(), barcodes.end(), 0, 
			[](const int acc, const barcode& barcode) { return acc + shortest_printer_length(barcode); });
	}
	
	static int run_part_two(const std::vector<barcode>& barcodes)
	{
		const barcode complete_barcode{std::accumulate(barcodes.begin(), barcodes.end(), std::string{}, 
			[](const std::string& acc, const barcode& barcode) { return acc + barcode.print(); })};
		return shortest_printer_length(complete_barcode);
	}

	template<run_type Type>
	static void run(const std::string_view file)
	{
		auto scope = aoc::scope<std::milli>(file);

		const auto input_file = aoc::find_input<Type>();
		
		auto barcodes = from_file(input_file);
		
		aoc::assert_result<Type>(31, timed<std::milli>("Part one",
				[&] { return run_part_one(barcodes); },
				[](const auto& result) { return std::format("result: {}", result); }),
				"Part one failed");

		aoc::assert_result<Type>(16, timed<std::milli>("Part two",
				[&] { return run_part_two(barcodes); },
				[](const auto& result) { return std::format("result: {}", result); }),
				"Part two failed");
	}
}

int main()
{
	auto scope = aoc::scope<std::milli>("Day 4");
	try
	{
		aoc::day_4::run<aoc::run_type::example>("example");
		aoc::day_4::run<aoc::run_type::real>("input");
	}
	catch (const std::exception& ex)
	{
		std::println(std::cerr, "{}", ex.what());
	}
}