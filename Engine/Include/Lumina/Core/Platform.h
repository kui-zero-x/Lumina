#pragma once

// Windows
#if defined(_WIN32)
	#define LM_PLATFORM_WINDOWS 1
#else
	#define LM_PLATFORM_WINDOWS 0
#endif

// Linux
#if defined(__linux__)
	#define LM_PLATFORM_LINUX 1
#else
	#define LM_PLATFORM_LINUX 0
#endif

// macOS
#if defined(__APPLE__)
	#define LM_PLATFORM_MACOS 1
#else
	#define LM_PLATFORM_MACOS 0
#endif