#pragma once
#include "../src/Sorting.h"
#include <chrono>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string>

template<typename T>
struct Algorithm
{
    const char* name;
    void (*sort)(std::vector<T>&);
};

template<typename T>
std::vector<Algorithm<T>> Algorithms()
{
    using namespace NBenchmark;
    return {{"BubbleSortClassic", BubbleSortClassic<T>},
            {"BubbleSortOptimized", BubbleSortOptimized<T>},
            {"InsertionSort", InsertionSort<T>},
            {"SelectionSort", SelectionSort<T>},
            {"std::sort", StdSort<T>}};
}

// Count comparisons and calls to swap separately from the timed run.
struct Counted
{
    int value;
    inline static long long comparisons = 0;
    inline static long long swaps = 0;

    bool operator<(const Counted& other) const
    {
        ++comparisons;
        return value < other.value;
    }

    friend void swap(Counted& a, Counted& b)
    {
        ++swaps;
        std::swap(a.value, b.value);
    }
};

inline std::vector<int> MakeData(int n, const std::string& kind)
{
    std::vector<int> a(n);
    std::iota(a.begin(), a.end(), 0);
    std::mt19937 gen(2026);
    if (kind == "random")
        std::shuffle(a.begin(), a.end(), gen);
    else if (kind == "reverse")
        std::reverse(a.begin(), a.end());
    else if (kind == "almost" && n >= 2)
    {
        std::uniform_int_distribution<int> pos(0, n - 1);
        for (int k = 0; k < n / 100; ++k)
        {
            int i = pos(gen), j = pos(gen);
            while (i == j) j = pos(gen);
            std::swap(a[i], a[j]);
        }
    }
    return a;
}

inline bool Check(const std::vector<int>& a)
{
    if (!std::is_sorted(a.begin(), a.end())) return false;
    for (std::size_t i = 0; i < a.size(); ++i)
        if (a[i] != static_cast<int>(i)) return false;
    return true;
}

inline double MedianTime(const std::vector<int>& data, Algorithm<int> alg)
{
    using Clock = std::chrono::steady_clock;
    using Microseconds = std::chrono::duration<double, std::micro>;
    std::vector<double> times;
    int batch = 1;

    // First run warms up the code and sets the batch size for fast sorts.
    for (int repeat = 0; repeat <= 5; ++repeat)
    {
        std::vector<std::vector<int>> copies(batch, data);
        auto start = Clock::now();
        for (auto& copy : copies) alg.sort(copy);
        double us = Microseconds(Clock::now() - start).count() / batch;
        for (const auto& copy : copies)
            if (!Check(copy)) throw std::runtime_error(alg.name);

        if (repeat == 0)
            batch = std::min(512, 1 + int(500.0 / std::max(us, 0.1)));
        else
            times.push_back(us);
    }
    std::sort(times.begin(), times.end());
    return times[2];
}

inline int Experiment()
{
    auto plain = Algorithms<int>();
    auto counted = Algorithms<Counted>();
    std::cout << "data,n,algorithm,median_us,comparisons,swaps\n";
    std::cout << std::fixed << std::setprecision(3);
    for (auto kind : {"random", "sorted", "reverse", "almost"})
    {
        for (int n : {1000, 2000, 4000, 8000})
        {
            auto data = MakeData(n, kind);
            for (std::size_t i = 0; i < plain.size(); ++i)
            {
                double us;
                try { us = MedianTime(data, plain[i]); }
                catch (const std::exception& e)
                {
                    std::cerr << "Sort failed: " << e.what() << '\n';
                    return 1;
                }

                std::vector<Counted> a;
                for (int x : data) a.push_back({x});
                Counted::comparisons = Counted::swaps = 0;
                counted[i].sort(a);
                const auto comparisons = Counted::comparisons;
                const auto swaps = Counted::swaps;
                if (!std::is_sorted(a.begin(), a.end())) return 1;
                for (int j = 0; j < n; ++j)
                    if (a[j].value != j) return 1;

                std::cout << kind << ',' << n << ',' << plain[i].name << ','
                          << us << ',' << comparisons << ',' << swaps << std::endl;
            }
        }
    }
    return 0;
}
