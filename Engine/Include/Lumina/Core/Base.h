#pragma once

#include "Config.h"
#include "Platform.h"
#include "Compiler.h"
#include "Defines.h"
#include "Export.h"
#include "Version.h"
#include "BuildConfig.h"
#include "EnumFlags.h"


#include <functional>
#include <utility>


#define LM_BIND_EVENT_FN(fn) \
    [this](auto&&... args) \
    -> decltype(auto) \
    { \
        return this->fn( \
            std::forward<decltype(args)>(args)...); \
    }