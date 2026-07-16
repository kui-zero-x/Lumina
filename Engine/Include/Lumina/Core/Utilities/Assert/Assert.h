#pragma once

#include "../Log/Log.h"

// 跨平台
#ifdef _MSC_VER
    #define LM_BREAK() __debugbreak()
#else
    #define LM_BREAK() __builtin_trap()
#endif

// 全局断言宏
#ifdef LM_ENABLE_ASSERTS
    #define LM_ASSERT(x, ...) \
        if (!(x)) { \
            LM_CLIENT_ERROR("Assertion Failed: {0}", __VA_ARGS__); \
            LM_BREAK(); \
        }

    #define LM_CORE_ASSERT(x, ...) \
        if (!(x)) { \
            LM_CORE_ERROR("Assertion Failed: {0}", __VA_ARGS__); \
            LM_BREAK(); \
        }
#else
    #define LM_ASSERT(x, ...)
    #define LM_CORE_ASSERT(x, ...)
#endif