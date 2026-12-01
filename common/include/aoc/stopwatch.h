#pragma once
#include <chrono>

namespace aoc
{
	class stopwatch
	{
		using clock = std::chrono::high_resolution_clock;

	public:
		stopwatch() : m_start_(clock().now()) {}

		void restart()
		{
			m_start_ = clock().now();
		}

		[[nodiscard]] std::chrono::nanoseconds duration() const
		{
			return clock().now() - m_start_;
		}

	private:
		clock::time_point m_start_;
	};
}