#pragma once
#include "OpenGLError.h"

#ifdef LM_DEBUG
    #define LM_GL_CALL(x)                       \
        do                                      \
        {                                       \
            Lumina::OpenGLError::ClearErrors(); \
            x;                                  \
            Lumina::OpenGLError::CheckErrors(); \
        } while(false)

    #define LM_GL_CALL_RET(x, result)           \
        do                                      \
        {                                       \
            Lumina::OpenGLError::ClearErrors(); \
            result = x;                         \
            Lumina::OpenGLError::CheckErrors(); \
        } while(false)

    #define LM_GL_CHECK()                       \
        Lumina::OpenGLError::CheckErrors();     
#else
    #define LM_GL_CALL(x) x

    #define LM_GL_CALL_RET(x, result) \
        result = x
#endif