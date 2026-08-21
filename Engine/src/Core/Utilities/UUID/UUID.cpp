#include "Lumina/Core/Utilities/UUID/UUID.h"
#include <random>

namespace Lumina
{
    static std::random_device s_RandomDevice;
    static std::mt19937_64 s_EngineRandom(s_RandomDevice());
    static std::uniform_int_distribution<std::uint64_t> s_UniformDistribution;

    UUID::UUID()
        : m_UUID(s_UniformDistribution(s_EngineRandom))
    {
    }

    UUID::UUID(std::uint64_t id)
        : m_UUID(id)
    {
    }
}