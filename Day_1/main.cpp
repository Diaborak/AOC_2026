// AOC_1.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <fstream>
#include <exception>
#include <string>
#include <unordered_map>
#include <cstdint>
#include <array>
#include <functional>
#include <print>
#include <chrono>
#include <algorithm>
#include <string_view>
#include "stopwatch.h"
#include "helpers.h"

template<size_t COUNT = 3, typename Pred = std::ranges::less>
std::array<uint32_t, COUNT> part_shared(std::unordered_map<uint32_t, uint32_t> tally, Pred pred = {})
{
    std::array<uint32_t, COUNT> max_elements{};

    for (std::size_t i = 0; i < COUNT; i++)
    {
        auto max_element = std::ranges::max_element(tally, pred, [](const auto& kvp) { return kvp.second; });
        if (max_element != tally.end())
        {
            max_elements[i] = max_element->first;
            tally.erase(max_element);
        }
    }

    return max_elements;
}

template<size_t COUNT = 3>
static std::array<uint32_t, COUNT> part_one(const std::unordered_map<uint32_t, uint32_t>& tally)
{
    return part_shared(tally);
}

template<size_t COUNT = 3>
static std::array<uint32_t, COUNT> part_two(const std::unordered_map<uint32_t, uint32_t>& tally)
{
    return part_shared(tally, std::ranges::greater{});
}

static std::unordered_map<uint32_t, uint32_t> get_input(std::string_view input_file)
{
    std::unordered_map<uint32_t, uint32_t> tally{};

    std::ifstream file = skip_utf8_bom(std::ifstream{ std::string(input_file) }); 

    std::string line;

    while (std::getline(file, line))
    {
        try
        {
            tally[std::stoi(line)]++;
        }
        catch (const std::exception& ex)
        {
            std::cerr << ex.what() << std::endl;
        }
    }

    return tally;
}

const static std::string input_file = AOC_DAY_DIR "input.txt";

int main()
{
    stopwatch global_sw{};

    const std::unordered_map<uint32_t, uint32_t> tally = []() 
        {
            stopwatch sw{};
            auto temp = get_input(input_file);
            auto duration = sw.duration();
            std::println("Input parsed in {}us found {} ids.", duration.count() / 1000.0f, temp.size());
            return temp;
        }();

    auto to_result = [](const auto& array) { return std::ranges::fold_left(array, 1, std::multiplies{}); };
    
    {
        stopwatch sw{};
        auto result = part_one(tally);
        auto duration = sw.duration();
        std::println("[Part one] intermediate: {}, result: {} in {}us.", result, to_result(result), duration.count() / 1000.0f);
    }

    {
        stopwatch sw{};
        auto result = part_two(tally);
        auto duration = sw.duration();
        std::println("[Part two] intermediate: {}, result: {} in {}us.", result, to_result(result), duration.count() / 1000.0f);
    }

    std::println("Whole program ran in {}us.", global_sw.duration().count() / 1000.0f);
}