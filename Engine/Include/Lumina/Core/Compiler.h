#pragma once

#if defined(_MSC_VER)
	#define LM_COMPILER_MSVC 1
#else
	#define LM_COMPILER_MSVC 0
#endif

#if defined(__clang__)
	#define LM_COMPILER_CLANG 1
#else
	#define LM_COMPILER_CLANG 0
#endif

#if defined(__GNUC__) && !defined(__clang__)
	#define LM_COMPILER_GCC 1
#else
	#define LM_COMPILER_GCC 0
#endif