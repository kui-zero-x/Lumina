#pragma once

#include <type_traits>

namespace Lumina
{

    template<typename Enum>
    struct EnableEnumFlags
    {
        static constexpr bool Enabled = false;
    };


    #define LM_ENABLE_ENUM_FLAGS(EnumType)                 \
    template<>                                             \
    struct EnableEnumFlags<EnumType>                       \
    {                                                      \
        static constexpr bool Enabled = true;              \
    };


    template<typename Enum>
    constexpr bool IsEnumFlagsEnabled()
    {
        return EnableEnumFlags<Enum>::Enabled;
    }


    template<typename Enum>
        requires EnableEnumFlags<Enum>::Enabled
    constexpr bool EnumHasFlag(Enum value, Enum flag)
    {
        using Underlying = std::underlying_type_t<Enum>;

        return (static_cast<Underlying>(value) & static_cast<Underlying>(flag)) != 0;
    }


    template<typename Enum>
    requires EnableEnumFlags<Enum>::Enabled
    constexpr Enum operator|(Enum lhs, Enum rhs)
    {
        using Underlying = std::underlying_type_t<Enum>;

        return static_cast<Enum>(static_cast<Underlying>(lhs) | static_cast<Underlying>(rhs));
    }


    template<typename Enum>
    requires EnableEnumFlags<Enum>::Enabled
    constexpr Enum operator&(Enum lhs, Enum rhs)
    {
        using Underlying = std::underlying_type_t<Enum>;

        return static_cast<Enum>(static_cast<Underlying>(lhs) & static_cast<Underlying>(rhs));
    }


    template<typename Enum>
    requires EnableEnumFlags<Enum>::Enabled
    constexpr Enum operator^(Enum lhs, Enum rhs)
    {
        using Underlying = std::underlying_type_t<Enum>;

        return static_cast<Enum>(static_cast<Underlying>(lhs) ^ static_cast<Underlying>(rhs));
    }


    template<typename Enum>
    requires EnableEnumFlags<Enum>::Enabled
    constexpr Enum operator~(Enum value)
    {
        using Underlying = std::underlying_type_t<Enum>;

        return static_cast<Enum>(~static_cast<Underlying>(value));
    }


    template<typename Enum>
    requires EnableEnumFlags<Enum>::Enabled
    constexpr Enum& operator|=(Enum& lhs, Enum rhs)
    {
        lhs = lhs | rhs;
        return lhs;
    }


    template<typename Enum>
    requires EnableEnumFlags<Enum>::Enabled
    constexpr Enum& operator&=(Enum& lhs, Enum rhs)
    {
        lhs = lhs & rhs;
        return lhs;
    }


    template<typename Enum>
    requires EnableEnumFlags<Enum>::Enabled
    constexpr Enum& operator^=(Enum& lhs, Enum rhs)
    {
        lhs = lhs ^ rhs;
        return lhs;
    }

}