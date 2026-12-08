#include <iostream>
#include <string>
#include <utility>
#include <fstream>
#include <algorithm>
#include <array>
#include <vector>
#include <filesystem>
#include <queue>
#include <ranges>
#include <regex>
#include <unordered_map>
#include <unordered_set>

#include <aoc/timing.h>
#include <aoc/input.h>

namespace aoc::day_6
{
	using lights = std::unordered_map<int, std::vector<int>>;
	
	class grid
	{
	public:
		explicit grid(const int size) : m_size_(size), m_grid_(m_size_ * m_size_) { }
		
		int size() const { return m_size_; }
		
		[[nodiscard]] int at(const int x, const int y) const
		{
			return m_grid_[index(x, y)];
		}

		[[nodiscard]] std::pair<int, int> coordinates(const int value) const
		{
			for (int i = 0; i < m_size_ * m_size_; i++)
			{
				if (m_grid_[i] == value)
				{
					return to_logical(i % m_size_, i / m_size_);
				}
			}

			return { -1, -1 }; 
		}
		
		void set(const int x, const int y, const int value)
		{
			m_grid_[index(x, y)] = value;
		}

		[[nodiscard]] std::string to_string() const
		{
			std::stringstream result{};
			for (int y = 0; y < m_size_; y++)
			{
				for (int x = 0; x < m_size_; x++)
				{
					std::print(result, "{:5}", m_grid_[index(x, y)]);
				}
				std::println(result);
			}
			return result.str();
		}
		
		void transpose() { m_transposed_ = !m_transposed_; }
		void flip_horizontal()
		{
			if (m_transposed_)
			{
				m_flip_y_ = !m_flip_y_;
			}
			else
			{
				m_flip_x_ = !m_flip_x_;
			}
		}
		
		void flip_vertical()
		{
			if (m_transposed_)
			{
				m_flip_x_ = !m_flip_x_;
			}
			else
			{
				m_flip_y_ = !m_flip_y_;
			}
		}
		
		void rotate_clockwise()
		{
			flip_vertical();
			transpose();
		}
		
		void rotate_counter_clockwise()
		{
			transpose();
			flip_vertical();
		}
		
	private:
		[[nodiscard]] int index(int x, int y) const
		{
			if (m_transposed_) std::swap(x, y);
			if (m_flip_x_) x = m_size_ - 1 - x;
			if (m_flip_y_) y = m_size_ - 1 - y;
			return y * m_size_ + x;
		}

		[[nodiscard]] std::pair<int, int> to_logical(int x, int y) const
		{
			if (m_flip_x_) x = m_size_ - 1 - x;
			if (m_flip_y_) y = m_size_ - 1 - y;
			if (m_transposed_) std::swap(x, y);
			return { x, y };
		}
		
		bool m_transposed_ = false;
		bool m_flip_x_ = false;
		bool m_flip_y_ = false;
		int m_size_;
		std::vector<int> m_grid_;
	};
	
	
	static void add_light(lights& lights, const int id, const std::vector<int>& connections)
	{
		if (const auto entry = lights.find(id); entry != lights.end())
		{
			entry->second.insert(entry->second.end(), connections.begin(), connections.end());
		}
		else
		{
			lights[id] = connections;
		}
		
		for (auto connection : connections)
		{
			if (auto entry = lights.find(connection); entry != lights.end())
			{
				entry->second.push_back(id);
			}
			else
			{
				lights[connection] = { id };
			}
		}
	}
	
	static lights from_file(const std::filesystem::path& input_file)
	{
		static const std::regex pattern{ R"((\d+))" };
		
		std::ifstream stream = aoc::skip_utf8_bom(std::ifstream{ input_file });
		std::string line{};

		lights result{};
		while (std::getline(stream, line))
		{
			auto begin = std::sregex_iterator(line.begin(), line.end(), pattern);
			auto end = std::sregex_iterator();
			
			int id = std::stoi(begin->str());
			++begin;
			std::vector<int> connections;
			for (std::sregex_iterator i = begin; i != end; ++i)
			{
				connections.push_back(std::stoi(i->str()));
			}
			
			add_light(result, id, connections);
		}

		return result;
	}
	
	static int distance(const lights& lights, const int from, const int to)
	{
		std::unordered_set<int> visited{};
		std::queue<std::pair<int, int>> queue{};
		
		queue.push({ from, 0 });
		
		while (!queue.empty())
		{
			const auto [current, distance] = queue.front();
			queue.pop();
			
			if (current == to)
			{
				return distance;
			}
			
			if (visited.contains(current))
			{
				continue;
			}
			
			visited.insert(current);
			
			for (const auto& connection : lights.at(current))
			{
				queue.push({ connection, distance + 1 });
			}
		}
		
		return -1;
	}
	
	static std::vector<int> get_corners(const lights& lights)
	{
		return lights 
			| std::views::keys
			| std::views::filter([&](const int id) { return lights.at(id).size() == 2; })
			| std::ranges::to<std::vector<int>>();
	}
	
	static grid generate_grid(const lights& lights)
	{
		const auto corners = get_corners(lights);
		const auto first_corner = corners[0];
		
		std::unordered_map<int, int> distances_to_first_corner{};
		for (const auto id : lights | std::views::keys)
		{
			distances_to_first_corner[id] = distance(lights, first_corner, id);
		}

		auto possible_other_corners = corners 
				| std::views::transform([&](const int id) { return std::make_pair(id, distances_to_first_corner[id]); })
				| std::views::filter([&](const auto& pair) { return pair.second > 0; });
		
		auto [other_corner, size] = *std::ranges::min_element(possible_other_corners,
		                                            [](const auto& a, const auto& b) { return a.second < b.second; });
		
		std::unordered_map<int, int> distances_to_other_corner{};
		for (const auto id : lights | std::views::keys)
		{
			distances_to_other_corner[id] = distance(lights, other_corner, id);
		}
		
		grid grid{ size + 1 };

		for (auto light : lights | std::views::keys)
		{
			const auto distance_first_corner = distances_to_first_corner[light];
			const auto distance_other_corner = distances_to_other_corner[light];
			const int row = (distance_first_corner + distance_other_corner - size) / 2;
			const int colum = distance_first_corner - row;
			
			grid.set(colum, row, light);
		}
		
		return grid;
	}
	
	static int run_part_one(const lights& lights)
    {
		const auto grid = generate_grid(lights);
		
		return grid.at(grid.size() / 2, grid.size() / 2);
    }

	static auto create_check_function(const grid& grid, const std::pair<int, int>& offset)
	{
		return [&](const int id, const int x, const int y)
		{
			const auto [check_x, check_y] = grid.coordinates(id);
			return check_x + offset.first == x && check_y + offset.second == y;
		};
	}
	
	template<run_type Type>
	static std::pair<int, int> run_part_two(const lights& lights)
	{
		auto grid = generate_grid(lights);
		
		if constexpr (Type == run_type::example)
		{
			for (int i = 0; i < 8; ++i)
			{
				auto [x, y] = grid.coordinates(1);

				auto offset = std::pair{ 11 - x, 20 - y };

				if (auto check = create_check_function(grid, offset); 
					check(1, 11, 20) &&
					check(2, 10, 22) &&
					check(3, 12, 20))
				{
					auto [result_x, result_y] = grid.coordinates(7);
					return { result_x + offset.first, result_y + offset.second};
				}

				grid.rotate_clockwise();

				if (i == 3)
				{
					grid.flip_horizontal();
				}
			}
		
			return { 1, 1 };
		}
		else
		{
			for (int i = 0; i < 8; ++i)
			{
				auto [x, y] = grid.coordinates(1);

				auto offset = std::pair{ 47 - x, 30 - y };

				if (auto check = create_check_function(grid, offset); 
					check(1, 47, 30) &&
					check(2, 29, 59) &&
					check(3, 56, 35))
				{
					auto [result_x, result_y] = grid.coordinates(2026);
					return { result_x + offset.first, result_y + offset.second};
				}

				grid.rotate_clockwise();

				if (i == 3)
				{
					grid.flip_horizontal();
				}
			}
		
			return { 1, 1 };	
		}
	}

	template<run_type Type>
	static void run(const std::string_view file)
	{
		auto scope = aoc::scope<std::milli>(file);

		const auto input_file = aoc::find_input<Type>();
		
		auto lights = timed("Parse file",[&]{ return from_file(input_file); });
		
		aoc::assert_result<Type>(6, timed<std::milli>("Part one",
				[&] { return run_part_one(lights); },
				[](const auto& result) { return std::format("result: {}", result); }),
				"Part one failed");
		
		aoc::assert_result<Type>(std::pair{12, 22}, timed<std::milli>("Part two",
				[&] { return run_part_two<Type>(lights); },
				[](const auto& result) { return std::format("result: {}", result); }),
				"Part two failed");
	}
}

int main()
{
	auto scope = aoc::scope<std::milli>("Day 6");
	try
	{
		aoc::day_6::run<aoc::run_type::example>("example");
		aoc::day_6::run<aoc::run_type::real>("input");
	}
	catch (const std::exception& ex)
	{
		std::println(std::cerr, "{}", ex.what());
	}
}