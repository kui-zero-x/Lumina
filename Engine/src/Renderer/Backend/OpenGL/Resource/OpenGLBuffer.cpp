#include "Lumina/Renderer/Backend/OpenGL/Resource/OpenGLBuffer.h"
#include "Lumina/Renderer/Backend/OpenGL/Debug/OpenGLDebugMacros.h"

namespace Lumina
{

    OpenGLBuffer::OpenGLBuffer(const BufferDesc& desc)
        : m_Description(desc)
    {
        LM_GL_CALL(glCreateBuffers(1, &m_Buffer));

        LM_GL_CALL(glNamedBufferStorage(m_Buffer, static_cast<GLsizeiptr>(desc.Size), desc.initialData, 0)); // 0 -> immutable storage
    }

    OpenGLBuffer::~OpenGLBuffer()
    {
        if (m_Buffer != 0)
        {
            glDeleteBuffers(1, &m_Buffer);
        }
    }

    const BufferDesc& OpenGLBuffer::GetDescription() const
    {
        return m_Description;
    }

    GLuint OpenGLBuffer::GetHandle() const
    {
        return m_Buffer;
    }

}