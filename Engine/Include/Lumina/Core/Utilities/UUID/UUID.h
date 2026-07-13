#pragma once

#include <cstdint>
#include <functional>

namespace Lumina
{
    class UUID
    {
    public:
        UUID();
        UUID(uint64_t id);

        UUID(const UUID&) = default;
        UUID& operator=(const UUID&) = default;

        operator uint64_t() const { return m_UUID; } // 隐式转换运算符：相当于 uint64_t raw = id.operator uint64_t() 在需要的地方自动转换

        bool operator==(const UUID& other) const { return m_UUID == other.m_UUID; }
        bool operator!=(const UUID& other) const { return m_UUID != other.m_UUID; }

    private:
        uint64_t m_UUID;
    };
}

namespace std
{
    template<>
    struct hash<Lumina::UUID>
    {
        size_t operator()(const Lumina::UUID& id) const
        {
            return (uint64_t)id;
        }
    };
}