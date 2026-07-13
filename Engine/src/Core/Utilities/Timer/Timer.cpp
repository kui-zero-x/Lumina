#include "Lumina/Core/Utilities/Timer/Timer.h"

namespace Lumina
{
    Timer::Timer()
    {
        Reset();
    }

    void Timer::Reset()
    {
        m_Start = Clock::now();
    }

    double Timer::Elapsed() const
    {
        return std::chrono::duration<double>(
            Clock::now() - m_Start
        ).count();
    }

    double Timer::ElapsedMillis() const
    {
        return Elapsed() * 1000.0f;
    }
}