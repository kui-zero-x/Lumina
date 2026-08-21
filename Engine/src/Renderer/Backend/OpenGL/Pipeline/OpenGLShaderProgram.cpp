#include "Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLShaderProgram.h"
#include "Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLShader.h"
#include "Lumina/Renderer/Backend/OpenGL/Debug/OpenGLError.h"
#include "Lumina/Renderer/Backend/OpenGL/Debug/OpenGLDebugMacros.h"

namespace Lumina
{

    OpenGLShaderProgram::OpenGLShaderProgram(const ShaderProgramDesc& desc)
        : m_Description(desc)
    {
        Link();
    }

    OpenGLShaderProgram::~OpenGLShaderProgram()
    {
        if (m_Program != 0)
        {
            glDeleteProgram(m_Program);
        }
    }

    bool OpenGLShaderProgram::Link()
    {
        auto* vertexShader = static_cast<OpenGLShader*>(m_Description.VertexShader);

        auto* fragmentShader = static_cast<OpenGLShader*>(m_Description.FragmentShader);

        LM_GL_CALL_RET(glCreateProgram(), m_Program);

        if (vertexShader)
        {
            LM_GL_CALL(glAttachShader(m_Program, vertexShader->GetHandle()));
        }

        if (fragmentShader)
        {
            LM_GL_CALL(glAttachShader(m_Program, fragmentShader->GetHandle()));
        }

        glLinkProgram(m_Program);

        if (!OpenGLError::CheckProgramLink(m_Program))
        {
            return false;
        }

        if (vertexShader)
        {
            LM_GL_CALL(glDetachShader(m_Program, vertexShader->GetHandle()));
        }

        if (fragmentShader)
        {
            LM_GL_CALL(glDetachShader(m_Program, fragmentShader->GetHandle()));
        }

        return true;
    }

    const ShaderProgramDesc& OpenGLShaderProgram::GetDescription() const
    {
        return m_Description;
    }

    GLuint OpenGLShaderProgram::GetHandle() const
    {
        return m_Program;
    }

}