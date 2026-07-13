#include "Lumina/Core/Utilities/Time/Time.h"

namespace Lumina
{
    Time::TimePoint Time::s_StartTime;
    Time::TimePoint Time::s_LastFrameTime;

    float  Time::s_DeltaTime = 0.0f;
    double Time::s_TotalTime = 0.0f;

    void Time::Init()
    {
        s_StartTime = Clock::now();
        s_LastFrameTime = s_StartTime;

        s_DeltaTime = 0.0f;
        s_TotalTime = 0.0f;
    }

    void Time::Update()
    {
        TimePoint now = Clock::now();

        s_DeltaTime = std::chrono::duration<float>(now - s_LastFrameTime).count();
        s_TotalTime = std::chrono::duration<double>(now - s_StartTime).count();

        s_LastFrameTime = now;
    }
}