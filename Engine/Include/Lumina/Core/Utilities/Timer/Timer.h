#pragma once

#include <chrono>

namespace Lumina
{
    class Timer
    {
    public:
        Timer();

        void Reset();

        double Elapsed() const;

        double ElapsedMillis() const;

    private:
        using Clock = std::chrono::steady_clock;
        using TimePoint = Clock::time_point;

        TimePoint m_Start;
    };
}