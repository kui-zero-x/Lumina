#include "Lumina/Renderer/Backend/OpenGL/Debug/OpenGLError.h"
#include "Lumina/Core/Utilities/Log/Log.h"

namespace Lumina
{

    bool OpenGLError::CheckShaderCompilation(GLuint shader)
    {
        GLint success = GL_FALSE;

        glGetShaderiv(
            shader,
            GL_COMPILE_STATUS,
            &success
        );

        if (success == GL_TRUE)
            return true;

        GLint length = 0;

        glGetShaderiv(
            shader,
            GL_INFO_LOG_LENGTH,
            &length
        );

        std::string log;
        log.resize(length);

        glGetShaderInfoLog(
            shader,
            length,
            nullptr,
            log.data()
        );

        LM_CORE_ERROR("Shader Compile Failed:\n{}", log);

        return false;
    }

    bool OpenGLError::CheckProgramLink(GLuint program)
    {
        GLint success = GL_FALSE;

        glGetProgramiv(
            program,
            GL_LINK_STATUS,
            &success
        );

        if (success == GL_TRUE)
            return true;

        GLint length = 0;

        glGetProgramiv(
            program,
            GL_INFO_LOG_LENGTH,
            &length
        );

        std::string log;
        log.resize(length);

        glGetProgramInfoLog(
            program,
            length,
            nullptr,
            log.data()
        );

        LM_CORE_ERROR("Program Link Failed:\n{}", log);

        return false;
    }

    bool OpenGLError::CheckErrors()
    {
        bool ok = true;

        while (GLenum error = glGetError())
        {
            ok = false;

            LM_CORE_ERROR("{}", ErrorToString(error));
        }

        return ok;
    }

    void OpenGLError::ClearErrors()
    {
        while (glGetError() != GL_NO_ERROR)
        {
        }
    }

    const char* OpenGLError::ErrorToString(GLenum error)
    {
        switch (error)
        {
            case GL_INVALID_ENUM:
                return "GL_INVALID_ENUM";

            case GL_INVALID_VALUE:
                return "GL_INVALID_VALUE";

            case GL_INVALID_OPERATION:
                return "GL_INVALID_OPERATION";

            case GL_OUT_OF_MEMORY:
                return "GL_OUT_OF_MEMORY";

            case GL_INVALID_FRAMEBUFFER_OPERATION:
                return "GL_INVALID_FRAMEBUFFER_OPERATION";

            default:
                return "UNKNOWN";
        }
    }

}