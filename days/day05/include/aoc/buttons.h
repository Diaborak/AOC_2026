#pragma once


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
        explicit add_button(int value) : m_value_(value)
        {
            for (int v = value; v >= 10; v /= 10) m_shift_ *= 10;
            m_shift_ *= 10;
        }
		
        int press(int input) const override
        {
            return input * m_shift_ + m_value_;
        }
		
    private:
        int m_value_{};
        int m_shift_{ 1 };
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
            int output{ 0 };
            int position{ 1 };
            for (; input > 0; input /= 10)
            {
                int digit = input % 10;
                if (digit == m_from_)
                {
                    digit = m_to_;
                }
                output += digit * position;
                position *= 10;
            }
            return output;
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
            int position{ 1 };
            for (; input > 0; input /= 8)
            {
                output = output + (input % 8) * position;
                position *= 10;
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
