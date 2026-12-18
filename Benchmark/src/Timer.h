#pragma once
#include <chrono>
#include <string>

namespace NBenchmark
{
class CTimer
{
    using Clock = std::chrono::steady_clock;
    std::string label;
    Clock::time_point start;

public:
    explicit CTimer(const std::string& label);
    ~CTimer();
};
}
