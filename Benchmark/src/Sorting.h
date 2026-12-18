#pragma once
#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

namespace NBenchmark
{
using std::size_t;
using std::swap;

template<typename T>
void BubbleSortClassic(std::vector<T>& a)
{
    const size_t n = a.size();
    if (n < 2) return;
    for (size_t i = 0; i < n - 1; ++i)
        for (size_t j = 0; j < n - 1; ++j)
            if (a[j + 1] < a[j])
                swap(a[j], a[j + 1]);
}

template<typename T>
void BubbleSortOptimized(std::vector<T>& a)
{
    const size_t n = a.size();
    if (n < 2) return;
    for (size_t i = 0; i < n - 1; ++i)
    {
        bool changed = false;
        // The last i elements are already in their final positions.
        for (size_t j = 0; j < n - 1 - i; ++j)
        {
            if (a[j + 1] < a[j])
            {
                swap(a[j], a[j + 1]);
                changed = true;
            }
        }
        if (!changed) break;
    }
}

template<typename T>
void InsertionSort(std::vector<T>& a)
{
    if (a.size() < 2) return;
    for (size_t i = 1; i < a.size(); ++i)
    {
        size_t j = i;
        while (j > 0 && a[j] < a[j - 1])
        {
            swap(a[j], a[j - 1]);
            --j;
        }
    }
}

template<typename T>
void SelectionSort(std::vector<T>& a)
{
    const size_t n = a.size();
    if (n < 2) return;
    for (size_t i = 0; i < n - 1; ++i)
    {
        size_t smallest = i;
        for (size_t j = i + 1; j < n; ++j)
            if (a[j] < a[smallest]) smallest = j;
        if (smallest != i) swap(a[i], a[smallest]);
    }
}

template<typename T>
void StdSort(std::vector<T>& a)
{
    std::sort(a.begin(), a.end());
}
}
