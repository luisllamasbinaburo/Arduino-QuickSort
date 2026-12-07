#include "QuickSortLib.h"
#include <algorithm>
#include <cstdint>
#include <functional>
#include <iostream>
#include <random>
#include <stdexcept>
#include <vector>

static void require(bool condition, const char* message)
{
    if (!condition) throw std::runtime_error(message);
}

template <typename T>
static void verify(std::vector<T> input)
{
    if (input.empty()) return; // The public API takes inclusive indices.
    std::vector<T> expected = input;
    std::sort(expected.begin(), expected.end());
    std::vector<T> ascending = input;
    QuickSort<T>::SortAscending(ascending.data(), 0, ascending.size() - 1);
    require(ascending == expected, "Ascending result differs from std::sort");
    std::reverse(expected.begin(), expected.end());
    QuickSort<T>::SortDescending(input.data(), 0, input.size() - 1);
    require(input == expected, "Descending result differs from std::sort");
    QuickSort<T>::SortDescencing(ascending.data(), 0, ascending.size() - 1);
    require(ascending == expected, "Legacy descending alias differs");
}

int main()
{
    try
    {
        // Exhaust every ternary array through length eight, including duplicates.
        size_t cases = 0;
        for (size_t length = 1; length <= 8; ++length)
        {
            size_t combinations = 1;
            for (size_t i = 0; i < length; ++i) combinations *= 3;
            for (size_t encoded = 0; encoded < combinations; ++encoded)
            {
                std::vector<int> values(length);
                size_t digits = encoded;
                for (size_t i = 0; i < length; ++i)
                {
                    values[i] = static_cast<int>(digits % 3) - 1;
                    digits /= 3;
                }
                verify(values);
                ++cases;
            }
        }
        verify<float>({0.9f, -0.3f, 0.1f, 2.7f, -2.1f, 0.1f});
        verify<double>({0.001, 0.0001, -0.0005, 0.0002});
        verify<uint32_t>({UINT32_MAX, 0, 2147483648u, 42, UINT32_MAX - 1});
        std::mt19937 random(1729);
        for (size_t length = 1; length < 1000; length += 17)
        {
            std::vector<int> values(length);
            for (size_t i = 0; i < length; ++i) values[i] = static_cast<int>(random() % 1001) - 500;
            verify(values);
            std::sort(values.begin(), values.end());
            verify(values);
            std::reverse(values.begin(), values.end());
            verify(values);
        }
        int range[] = {99, 5, 1, 3, -99};
        QuickSort<int>::SortAscending(range, 1, 3);
        require(range[0] == 99 && range[1] == 1 && range[2] == 3 && range[3] == 5 && range[4] == -99,
                "Subrange changed its sentinels or failed to sort");
        QuickSort<int>::SortDescending(range, 1, 3);
        require(range[1] == 5 && range[3] == 1, "Descending subrange failed");
        QuickSort<int>::SortAscending(range, 3, 1);
        require(range[1] == 5 && range[3] == 1, "Reversed range must be a no-op");
        QuickSort<int>::SortAscending(NULL, 0, 0);
        QuickSort<int>::SortDescending(NULL, 0, 10);
        std::cout << "Passed " << cases << " exhaustive arrays plus fractional, unsigned, random, sorted, and subrange cases.\n";
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
