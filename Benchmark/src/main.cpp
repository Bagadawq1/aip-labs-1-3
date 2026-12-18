#include "Sorting.h"
#include "Timer.h"
#include <iostream>

int main()
{
    std::vector<int> a = {5, 2, 4, 1, 3};
    {
        NBenchmark::CTimer timer("BubbleSortOptimized");
        NBenchmark::BubbleSortOptimized(a);
    }
    if (!std::is_sorted(a.begin(), a.end())) return 1;
    for (int value : a) std::cout << value << ' ';
    std::cout << '\n';
    return 0;
}
