#include "Experiment.h"
#include <iostream>
#include <functional>
#include <random>
#include <string>
#include <vector>

#include "../src/Timer.h"
#include "../src/Sorting.h"

std::vector<int> GenerateIntVector(size_t size, int minVal, int maxVal)
{
    std::mt19937 gen(2026);
    std::uniform_int_distribution<> dist(minVal, maxVal);

    std::vector<int> result(size);
    for (auto& val : result)
    {
        val = dist(gen);
    }

    return result;
}

std::vector<double> GenerateDoubleVector(size_t size, double minVal, double maxVal)
{
    std::mt19937 gen(2026);
    std::uniform_real_distribution<> dist(minVal, maxVal);

    std::vector<double> result(size);
    for (auto& val : result)
    {
        val = dist(gen);
    }

    return result;
}

std::vector<std::string> GenerateStringVector(size_t size, int minStringSize, int maxStringSize)
{
    std::mt19937 gen(2026);
    std::uniform_int_distribution<> len_dist(minStringSize, maxStringSize);
    std::uniform_int_distribution<> char_dist(97, 122);

    std::vector<std::string> result(size);
    for (auto& str : result)
    {
        size_t len = len_dist(gen);
        str.resize(len);
        for (auto& c : str)
        {
            c = char_dist(gen);
        }
    }

    return result;
}

class CTestCase
{
public:
    explicit CTestCase(const std::string& name, std::function<int()> test) :
        m_name(name),
        m_test(std::move(test))
    {
    }

    const std::string& GetName() const
    {
        return m_name;
    }

    int operator()() const
    {
        return m_test();
    }

private:
    const std::string m_name;
    const std::function<int()> m_test;
};


class CFixture
{
public:
    void AddTest(const CTestCase& test)
    {
        m_tests.emplace_back(std::move(test));
    }

    int Run()
    {
        std::cout << "Running " << m_tests.size() << " tests..." << std::endl;

        for (const auto& test : m_tests)
        {
            try
            {
                std::cout << "--------------------------------" << std::endl;
                std::cout << "Test " << test.GetName() << std::endl;
                std::cout << "--------------------------------" << std::endl;
                const auto result = test();
                if (result == 0)
                {
                    m_passed++;
                    std::cout << "[PASS] Test " << test.GetName() << std::endl;
                }
                else
                {
                    m_failed++;
                    std::cout << "[FAIL] Test " << test.GetName() << ": " << result << std::endl;
                }
            }
            catch (const std::exception& e)
            {
                m_failed++;
                std::cout << "[FAIL] Test " << test.GetName() << ": " << e.what() << std::endl;
            }
        }

        std::cout << "Results: " << m_passed << " passed, " << m_failed << " failed\n";
        return m_failed == 0 ? 0 : 1;
    }

private:
    std::vector<CTestCase> m_tests;
    int m_passed = 0;
    int m_failed = 0;
};

template<typename T>
int CheckSorts(const std::vector<T>& input)
{
    for (const auto& algorithm : Algorithms<T>())
    {
        auto copy = input;
        {
            NBenchmark::CTimer timer(algorithm.name);
            algorithm.sort(copy);
        }
        if (!std::is_sorted(copy.begin(), copy.end())) return 1;
        if (!std::is_permutation(input.begin(), input.end(), copy.begin())) return 1;
    }
    return 0;
}

int SortIntVector(size_t size, int minVal, int maxVal)
{
    const auto original = GenerateIntVector(size, minVal, maxVal);
    return CheckSorts(original);
}

int main(int argc, char* argv[])
{
    if (argc == 2 && std::string(argv[1]) == "--measure")
        return Experiment();
    if (argc != 1) return 1;

    CFixture f;
    f.AddTest(CTestCase{"Empty", [] { return CheckSorts<int>({}); }});
    f.AddTest(CTestCase{"Single", [] { return CheckSorts<int>({7}); }});
    f.AddTest(CTestCase{"Two", [] { return CheckSorts<int>({8, 2}); }});
    f.AddTest(CTestCase{"Duplicates", [] { return CheckSorts<int>({2, 2, 1, 1, 2}); }});
    f.AddTest(CTestCase{"Int1000", [] { return SortIntVector(1000, 0, 1000); }});
    f.AddTest(CTestCase{"Int5000", [] { return SortIntVector(5000, 0, 1000); }});
    f.AddTest(CTestCase{"LargeValues", [] { return SortIntVector(100, 10000000, 100000000); }});
    f.AddTest(CTestCase{"Double", [] { return CheckSorts(GenerateDoubleVector(500, -5, 5)); }});
    f.AddTest(CTestCase{"String", [] { return CheckSorts(GenerateStringVector(500, 1, 16)); }});
    return f.Run();
}
