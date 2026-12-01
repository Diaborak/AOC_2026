#pragma once
#include <filesystem>
#include <source_location>
#include <string_view>

#include "helpers.h"

namespace aoc
{
	[[nodiscard]] std::filesystem::path find_input(std::string_view file_name, const std::source_location& location = std::source_location::current());
	
	template<run_type Type>
	[[nodiscard]] std::filesystem::path find_input(const std::source_location& location = std::source_location::current())
	{
		if constexpr (Type == run_type::example)	
		{
			return find_input("example.txt", location);
		}
		else
		{
			return find_input("input.txt", location);
		}
	}
}
