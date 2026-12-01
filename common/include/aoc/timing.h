#pragma once
#include <print>
#include <aoc/stopwatch.h>

namespace aoc
{
	namespace detail
	{
		inline int depth = 0;

		template<typename Unit>
		void print(std::string_view label, std::string_view details, std::chrono::nanoseconds elapsed)
		{
			const std::chrono::duration<double, Unit> duration{ elapsed };
			const auto indent = depth * 2;
			if (details.empty())
			{
				std::println("{:{}}[{}] {:.1f}{:%q}", "", indent, label, duration.count(), duration);
			}
			else
			{
				std::println("{:{}}[{}] {} in {:.1f}{:%q}", "", indent, label, details, duration.count(), duration);
			}
		}
	}

	struct no_print
	{
		std::string operator()(const auto&) const { return {}; }
	};

	template<typename Unit = std::micro, typename Func, typename Print = no_print>
	auto timed(const std::string_view label, Func&& func, Print&& print = {})
	{
		const stopwatch sw{};
		if constexpr (std::is_void_v<std::invoke_result_t<Func&>>)
		{
			std::invoke(func);
			detail::print<Unit>(label, {}, sw.duration());
		}
		else
		{
			auto result = std::invoke(func);
			const auto elapsed = sw.duration();
			detail::print<Unit>(label, std::invoke(print, std::as_const(result)), elapsed);
			return result;
		}
	}

	template<typename Unit = std::micro>
	class scope
	{
	public:
		explicit scope(const std::string_view label) : m_label_(label)
		{
			std::println("{}[{}]", std::string(detail::depth * 2, ' '), m_label_);
			++detail::depth;
		}

		~scope()
		{
			--detail::depth;
			detail::print<Unit>(m_label_, "done", m_sw_.duration());
		}

		scope(const scope&) = delete;
		scope& operator=(const scope&) = delete;

	private:
		std::string m_label_{};
		stopwatch m_sw_{};
	};
}