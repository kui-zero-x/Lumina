#pragma once

#include <chrono>

namespace Lumina
{
    class Time
    {
    public:
        static void Init();
        static void Update();

        static float  GetDeltaTime() { return s_DeltaTime; }
        static double GetTotalTime() { return s_TotalTime; }

    private:
        using Clock = std::chrono::steady_clock;
        using TimePoint = Clock::time_point;

        static TimePoint s_StartTime;
        static TimePoint s_LastFrameTime;

        static float  s_DeltaTime;
        static double s_TotalTime;
    };
}