#include "Lumina/Renderer/Backend/OpenGL/Debug/OpenGLDebug.h"
#include "Lumina/Core/Utilities/Log/Log.h"
#include "Lumina/Renderer/Backend/OpenGL/Core/OpenGLCommon.h"

namespace Lumina
{

    bool OpenGLDebug::s_Initialized = false;
    bool OpenGLDebug::s_Supported = false;

    static bool HasDebugSupport()
    {
        return GLAD_GL_VERSION_4_5;
    }

    static const char* SourceToString(unsigned int source)
    {
        switch (source)
        {
        case GL_DEBUG_SOURCE_API:             return "API";
        case GL_DEBUG_SOURCE_WINDOW_SYSTEM:   return "WINDOW_SYSTEM";
        case GL_DEBUG_SOURCE_SHADER_COMPILER: return "SHADER_COMPILER";
        case GL_DEBUG_SOURCE_THIRD_PARTY:     return "THIRD_PARTY";
        case GL_DEBUG_SOURCE_APPLICATION:     return "APPLICATION";
        case GL_DEBUG_SOURCE_OTHER:           return "OTHER";
        default:                              return "UNKNOWN";
        }
    }

    static const char* TypeToString(unsigned int type)
    {
        switch (type)
        {
        case GL_DEBUG_TYPE_ERROR:               return "ERROR";
        case GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR: return "DEPRECATED_BEHAVIOR";
        case GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR:  return "UNDEFINED_BEHAVIOR";
        case GL_DEBUG_TYPE_PORTABILITY:         return "PORTABILITY";
        case GL_DEBUG_TYPE_PERFORMANCE:         return "PERFORMANCE";
        case GL_DEBUG_TYPE_OTHER:               return "OTHER";
        case GL_DEBUG_TYPE_MARKER:              return "MARKER";
        default:                                return "UNKNOWN";
        }
    }

    static const char* SeverityToString(unsigned int severity)
    {
        switch (severity)
        {
        case GL_DEBUG_SEVERITY_HIGH:         return "HIGH";
        case GL_DEBUG_SEVERITY_MEDIUM:       return "MEDIUM";
        case GL_DEBUG_SEVERITY_LOW:          return "LOW";
        case GL_DEBUG_SEVERITY_NOTIFICATION: return "NOTIFICATION";
        default:                             return "UNKNOWN";
        }
    }

    static void APIENTRY DebugMessageCallback(
        unsigned int source,
        unsigned int type,
        unsigned int id,
        unsigned int severity,
        int length,
        const char* message,
        const void* userParam)
    {
        (void)length;
        (void)userParam;

        const char* sourceName = SourceToString(source);
        const char* typeName = TypeToString(type);
        const char* severityName = SeverityToString(severity);

        switch (severity)
        {
        case GL_DEBUG_SEVERITY_HIGH:
        {
            LM_CORE_ERROR(
                "[OpenGL][{}][{}][{}][ID:{}] {}",
                sourceName,
                typeName,
                severityName,
                id,
                message);

            break;
        }

        case GL_DEBUG_SEVERITY_MEDIUM:
        {
            LM_CORE_WARN(
                "[OpenGL][{}][{}][{}][ID:{}] {}",
                sourceName,
                typeName,
                severityName,
                id,
                message);

            break;
        }

        case GL_DEBUG_SEVERITY_LOW:
        {
            LM_CORE_WARN(
                "[OpenGL][{}][{}][{}][ID:{}] {}",
                sourceName,
                typeName,
                severityName,
                id,
                message);

            break;
        }

        case GL_DEBUG_SEVERITY_NOTIFICATION:
        {
            LM_CORE_TRACE(
                "[OpenGL][{}][{}][{}][ID:{}] {}",
                sourceName,
                typeName,
                severityName,
                id,
                message);

            break;
        }

        default:
        {
            LM_CORE_WARN(
                "[OpenGL][{}][{}][{}][ID:{}] {}",
                sourceName,
                typeName,
                severityName,
                id,
                message);

            break;
        }
        }
    }

    void OpenGLDebug::Initialize()
    {
        if (s_Initialized)
            return;

        s_Initialized = true;

        s_Supported = HasDebugSupport();

        if (!s_Supported)
        {
            LM_CORE_WARN("OpenGL debug output is not supported by this context.");
            return;
        }

        glEnable(GL_DEBUG_OUTPUT);
        glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);

        glDebugMessageCallback(DebugMessageCallback, nullptr);

        glDebugMessageControl(
            GL_DONT_CARE,
            GL_DONT_CARE,
            GL_DEBUG_SEVERITY_NOTIFICATION, // ¹ýÂË OpenGL Notification
            0,
            nullptr,
            GL_FALSE);

        LM_CORE_INFO("OpenGL debug layer initialized");
    }

    void OpenGLDebug::Shutdown()
    {
        if (!s_Initialized)
            return;

        if (s_Supported)
        {
            glDisable(GL_DEBUG_OUTPUT);
            glDisable(GL_DEBUG_OUTPUT_SYNCHRONOUS);

            glDebugMessageCallback(nullptr, nullptr);
        }

        s_Supported = false;
        s_Initialized = false;
    }

    bool OpenGLDebug::IsSupported()
    {
        return s_Supported;
    }

    void OpenGLDebug::PushGroup(const char* name)
    {
        if (!s_Supported || name == nullptr)
            return;

        glPushDebugGroup(
            GL_DEBUG_SOURCE_APPLICATION,
            0,
            -1,
            name);
    }

    void OpenGLDebug::PopGroup()
    {
        if (!s_Supported)
            return;

        glPopDebugGroup();
    }

    void OpenGLDebug::LabelObject(
        unsigned int identifier,
        unsigned int object,
        const char* label)
    {
        if (!s_Supported || label == nullptr)
            return;

        glObjectLabel(
            identifier,
            object,
            -1,
            label);
    }

}