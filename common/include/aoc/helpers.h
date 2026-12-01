#pragma once
#include <cstring>
#include <iostream>

namespace aoc
{
	template<typename Stream>
	[[nodiscard]] Stream skip_utf8_bom(Stream stream)
	{
		const auto pos = stream.tellg();

		char bom[3]{};
		stream.read(bom, 3);

		if (stream.gcount() != 3 || std::memcmp(bom, "\xEF\xBB\xBF", 3) != 0)
		{
			stream.clear();
			stream.seekg(pos);
		}

		return stream;
	}
	
	enum struct run_type
	{
		example,
		real
	};

	template<run_type RunType>
	void assert_result(auto&& expected, auto&& result, const std::string_view message)
	{
		if constexpr (RunType == run_type::example)
		{
			if (expected != result)
			{
				std::println(std::cerr, "{}: expected {}, got {}", message, expected, result);
			}
		}
	}
}