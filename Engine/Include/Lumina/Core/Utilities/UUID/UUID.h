#pragma once

#include <cstdint>
#include <functional>
#include "../../Types.h"

namespace Lumina
{
    class UUID
    {
    public:
        UUID();
        UUID(u64 id);

        UUID(const UUID&) = default;
        UUID& operator=(const UUID&) = default;

        operator u64() const { return m_UUID; } // 隐式转换运算符：相当于 u64 raw = id.operator u64() 在需要的地方自动转换

        bool operator==(const UUID& other) const { return m_UUID == other.m_UUID; }
        bool operator!=(const UUID& other) const { return m_UUID != other.m_UUID; }

    private:
        u64 m_UUID;
    };
}

namespace std
{
    template<>
    struct hash<Lumina::UUID>
    {
        size_t operator()(const Lumina::UUID& id) const
        {
            return (u64)id;
        }
    };
}