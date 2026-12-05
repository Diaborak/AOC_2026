#pragma once
#include <algorithm>
#include <charconv>
#include <iosfwd>
#include <sstream>

namespace aoc::day_5
{
    class button
    {
    public:
        int press_capped(int input, int cap = 10000) const
        {
            int result = press(input);
            if (result >= cap)
            {
                return input;
            }
            return result;
        }
        virtual int press(int input) const = 0;
        virtual ~button() = default;
    };
    
    class noop_button : public button
    {
    public:
        int press(int input) const override
        {
            return input;
        }
    };
	
    class add_button : public button
    {
    public:
        explicit add_button(int value) : m_value_(value) { }
		
        int press(int input) const override
        {
            return input * 10 + m_value_;
        }
		
    private:
        int m_value_;
    };
	
    class multiply_button : public button
    {
    public:
        explicit multiply_button(int value) : m_value_(value) { }
		
        int press(int input) const override
        {
            return input * m_value_;
        }
		
    private:
        int m_value_;
    };
    
    class divide_button : public button
    {
    public:
        explicit divide_button(int value) : m_value_(value) { }
		
        int press(int input) const override
        {
            return input / m_value_;
        }
		
    private:
        int m_value_;
    };
	
    class exchange_button : public button
    {
    public:
        explicit exchange_button(int from, int to) : m_from_(from), m_to_(to) { }
		
        int press(int input) const override
        {
            std::stringstream ss{};
            ss << input;
            auto str = ss.str();
            std::ranges::replace(str, '0' + m_from_, '0' + m_to_);
            std::from_chars(str.data(), str.data() + str.size(), input);
            return input;
        }
		
    private:
        int m_from_;
        int m_to_;
    };
    
    class octal_button : public button
    {
    public:
        int press(int input) const override
        {
            int output{ 0 };
            for (int i = 0; input > 0; input /= 8, ++i)
            {
                output = output + (input % 8) * std::pow(10, i);
            }
            return output;
        }
    };
    
    class backspace_button : public button
    {
    public:
        int press(int input) const override
        {
            return input / 10;
        }
    };
}
