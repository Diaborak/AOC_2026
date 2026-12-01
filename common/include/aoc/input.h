#pragma once
#include <filesystem>
#include <source_location>
#include <string_view>

namespace aoc
{
	[[nodiscard]] std::filesystem::path find_input(
		std::string_view file_name,
		const std::source_location& location = std::source_location::current());
}
