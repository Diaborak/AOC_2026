#include <iostream>
#include <array>
#include <string>
#include <utility>
#include <fstream>
#include <algorithm>

#include <aoc/timing.h>
#include <aoc/input.h>

namespace aoc::day_3
{
	constexpr char tree = '#';
	constexpr char empty = '.';
	
	template<typename TField = char>
	class grid
	{
	public:
		grid(std::vector<TField> fields, const size_t width) : m_fields_(std::move(fields)), m_width_(width)
		{
			if (m_fields_.size() % m_width_ != 0)
			{
				throw std::runtime_error("Grid width does not evenly divide field count");
			}
		}

		[[nodiscard]] size_t width() const { return m_width_; }
		[[nodiscard]] size_t height() const { return m_fields_.size() / m_width_; }

		[[nodiscard]] TField at(const size_t x, const size_t y) const
		{
			return m_fields_[y * width() + x];
		}
		
		[[nodiscard]] bool contains(const size_t x, const size_t y) const
		{
			return x < width() && y < height();
		}
		
	private:
		std::vector<TField> m_fields_;
		size_t m_width_;
	};

	static grid<> from_file(const std::filesystem::path& input_file)
	{
		std::ifstream stream = skip_utf8_bom(std::ifstream{ input_file });
		std::string line{};
		std::vector<char> fields{};
		size_t width = 0;

		while (std::getline(stream, line))
		{
			if (width == 0)
			{
				width = line.size();
			}

			fields.insert(fields.end(), line.begin(), line.end());
		}

		return { std::move(fields), width };
	}

	struct square_kernel
	{
		size_t size;
		bool any_rotation;

		[[nodiscard]] size_t apply(const grid<>& grid, const size_t x, const size_t y) const
		{
			size_t hits = 0;
			for (size_t rotation = 0; rotation < (any_rotation ? size : 1); rotation++)
			{
				if (!grid.contains(x + rotation, y) || grid.at(x + rotation, y) != tree)
				{
					continue;
				}
				
				if (!grid.contains(x + size, y + rotation) || grid.at(x + size, y + rotation) != tree)
				{
					continue;
				}
				
				if (!grid.contains(x + size - rotation, y + size) || grid.at(x + size - rotation, y + size) != tree)
				{
					continue;
				}
				
				if (!grid.contains(x, y + size - rotation) || grid.at(x, y + size - rotation) != tree)
				{
					continue;
				}
				
				hits++;
			}
			
			return hits;
		}
	};

	static size_t apply_kernel(const grid<>& grid, const square_kernel& kernel)
	{
		size_t count = 0;
		for (size_t y = 0; y < grid.height() - kernel.size; y++)
		{
			for (size_t x = 0; x < grid.width() - kernel.size; x++)
			{
				count += kernel.apply(grid, x, y);
			}
		}
		return count;
	}

	static size_t run_part_one(const grid<>& grid)
	{
		auto kernel = square_kernel{ .size = grid.width() - 1, .any_rotation = false };

		size_t count = 0;
		while (kernel.size >= 1)
		{
			count += apply_kernel(grid, kernel);
			kernel.size--;
		}
		
		return count;
	}

	static size_t run_part_two(const grid<>& grid)
	{
		auto kernel = square_kernel{ .size = grid.width() - 1, .any_rotation = true };

		size_t count = 0;
		while (kernel.size >= 1)
		{
			count += apply_kernel(grid, kernel);
			kernel.size--;
		}
		
		return count;
	}
	

	template<run_type Type>
	static void run(const std::string_view file)
	{
		auto scope = aoc::scope<std::milli>(file);

		const auto input_file = aoc::find_input<Type>();
		
		auto grid = timed("Create grid",[&]{ return from_file(input_file); });
		
		aoc::assert_result<Type>(1, timed("Part one",
				[&] { return run_part_one(grid); },
				[](const auto& result) { return std::format("result: {}", result); }),
				"Part one failed");
		
		aoc::assert_result<Type>(5, timed("Part two",
				[&] { return run_part_two(grid); },
				[](const auto& result) { return std::format("result: {}", result); }),
				"Part two failed");
	}
}

int main()
{
	auto scope = aoc::scope<std::milli>("Day 3");
	try
	{
		aoc::day_3::run<aoc::run_type::example>("example");
		aoc::day_3::run<aoc::run_type::real>("input");
	}
	catch (const std::exception& ex)
	{
		std::println(std::cerr, "{}", ex.what());
	}
}