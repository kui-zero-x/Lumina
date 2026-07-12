#pragma once

#if defined(LM_CONFIG_DEBUG)
	#define LM_DEBUG 1
#else
	#define LM_DEBUG 0
#endif

#if defined(LM_CONFIG_RELEASE)
	#define LM_RELEASE 1
#else
	#define LM_RELEASE 0
#endif

#if defined(LM_CONFIG_DIST)
	#define LM_DIST 1
#else
	#define LM_DIST 0
#endif

#if (LM_DEBUG + LM_RELEASE + LM_DIST) != 1
	#error "Exactly one build configuration must be defined."
#endif