#include <iostream>
#include <array>
#include <print>
#include <string>
#include <utility>
#include <iostream>
#include <fstream>
#include <unordered_map>
#include <algorithm>

#include <aoc/timing.h>
#include <aoc/input.h>

namespace aoc::day_2
{
	constexpr static std::array pattern{ 'r', 'o', 'y', 'g', 'b', 'v' };
	static char waypoint_generator(uint32_t position)
	{
		return pattern[position % pattern.max_size()];
	}

	constexpr static std::array<char, 6> get_best_targets(const char current)
	{
		auto position_in_pattern = std::ranges::find(pattern, current);
		auto index = std::distance(pattern.begin(), position_in_pattern);

		std::array<char, 6> targets{};
		for (size_t i = 0; i < pattern.max_size(); i++)
		{
			targets[i] = pattern[(index + pattern.max_size() - i) % pattern.max_size()];
		}
		return targets;
	}

	class robot
	{
	public:
		robot(std::string instructions) : m_instructions_(std::move(instructions)) , m_current_pos_(m_instructions_.begin())
		{ }

		uint32_t run_part_one(auto&& generator)
		{
			while (m_current_pos_ != m_instructions_.end())
			{
				while (generator(++m_distance_) != *m_current_pos_) {}
				m_current_pos_++;
			}
			return m_distance_;
		}

		uint32_t run_part_two(auto&& generator)
		{
			while (!m_instructions_.empty())
			{
				auto best_targets = get_best_targets(generator(m_distance_));
				for (char best_target : best_targets)
				{
					auto nows_best_target = std::find(m_instructions_.begin(), m_instructions_.end(), best_target);
					if (nows_best_target != m_instructions_.end())
					{
						while (generator(++m_distance_) != *nows_best_target) { }
						m_instructions_.erase(nows_best_target);
						break;
					}
				}
			}
			return m_distance_;
		}

	private:
		std::string m_instructions_;
		std::string::iterator m_current_pos_;
		uint32_t m_distance_ = 0;
	};

	template<run_type Type>
	static void run(const std::string_view file)
	{
		auto scope = aoc::scope<std::milli>(file);

		const auto input_file = aoc::find_input<Type>();

		auto stream = skip_utf8_bom(std::ifstream{ input_file });
		std::string input{};
		
		std::getline(stream, input);

		{
			robot rob{ input };

			aoc::assert_result<Type>(23, timed("Part one",
				[&] { return rob.run_part_one(waypoint_generator); },
				[](const auto& result) { return std::format("result: {}", result); }),
				"Part one failed");
		}

		{
			robot rob{ input };
			aoc::assert_result<Type>(103, timed("Part two",
				[&] { return rob.run_part_two(waypoint_generator); },
				[](const auto& result) { return std::format("result: {}", result); }),
				"Part two failed");
		}
	}
}

int main()
{
	auto scope = aoc::scope<std::milli>("Day 2");
	try
	{
		aoc::day_2::run<aoc::run_type::example>("example");
		aoc::day_2::run<aoc::run_type::real>("input");
	}
	catch (const std::exception& ex)
	{
		std::println(std::cerr, "{}", ex.what());
	}
}