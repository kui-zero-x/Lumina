#include "Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLShader.h"
#include "Lumina/Renderer/Backend/OpenGL/Debug/OpenGLError.h"
#include "Lumina/Renderer/Backend/OpenGL/Core/OpenGLUtils.h"
#include "Lumina/Renderer/Backend/OpenGL/Core/OpenGLCommon.h"
#include "Lumina/Renderer/Backend/OpenGL/Debug/OpenGLDebugMacros.h"

namespace Lumina
{

    OpenGLShader::OpenGLShader(const ShaderDesc& desc)
        : m_Description(desc)
    {
        Compile();
    }

    OpenGLShader::~OpenGLShader()
    {
        if (m_Shader != 0)
        {
            LM_GL_CALL(glDeleteShader(m_Shader));
        }
    }

    bool OpenGLShader::Compile()
    {
        GLenum stage = ToOpenGLShaderStage(m_Description.Stage);

        LM_GL_CALL_RET(glCreateShader(stage), m_Shader);

        const char* source = m_Description.Source.c_str();

        LM_GL_CALL(glShaderSource(m_Shader, 1, &source, nullptr));

        glCompileShader(m_Shader);

        return OpenGLError::CheckShaderCompilation(m_Shader);
    }

    const ShaderDesc& OpenGLShader::GetDescription() const
    {
        return m_Description;
    }

    GLuint OpenGLShader::GetHandle() const
    {
        return m_Shader;
    }

}