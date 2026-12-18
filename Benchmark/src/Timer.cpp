#include "Timer.h"
#include <iostream>

namespace NBenchmark
{
CTimer::CTimer(const std::string& text) : label(text), start(Clock::now()) {}

CTimer::~CTimer()
{
    auto elapsed = Clock::now() - start;
    double us = std::chrono::duration<double, std::micro>(elapsed).count();
    std::cout << label << ": " << us << " microseconds\n";
}
}
