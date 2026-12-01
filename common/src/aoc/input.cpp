#include <aoc/input.h>

#include <format>
#include <stdexcept>
#include <string>
#include <system_error>

namespace aoc
{
	std::filesystem::path find_input(const std::string_view file_name, const std::source_location& location)
	{
		namespace fs = std::filesystem;

		std::string tried;
		for (const fs::path& dir : { fs::path(location.file_name()).parent_path(), fs::current_path() })
		{
			const fs::path candidate = dir / file_name;
			if (std::error_code ec; fs::is_regular_file(candidate, ec))
			{
				return candidate;
			}
			tried += std::format("\n  {}", candidate.string());
		}

		throw std::runtime_error(std::format("Could not find '{}'. Tried:{}", file_name, tried));
	}
}
