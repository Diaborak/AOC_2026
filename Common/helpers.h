#pragma once
#include <cstring>
#include <istream>

namespace aoc
{
	template<typename Stream>
	inline Stream skip_utf8_bom(Stream stream)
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
}