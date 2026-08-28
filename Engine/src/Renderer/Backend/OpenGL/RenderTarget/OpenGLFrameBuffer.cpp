#include "Lumina/Renderer/Backend/OpenGL/RenderTarget/OpenGLFrameBuffer.h"
#include "Lumina/Renderer/Backend/OpenGL/Resource/OpenGLTexture.h"
#include "Lumina/Core/Utilities/Log/Log.h"
#include "Lumina/Core/Utilities/Assert/Assert.h"
#include "Lumina/Renderer/Backend/OpenGL/Debug/OpenGLDebugMacros.h"

namespace Lumina
{

    OpenGLFrameBuffer::OpenGLFrameBuffer(const FrameBufferDesc& desc)
        : m_Description(desc)
    {
        Create();
    }

    OpenGLFrameBuffer::OpenGLFrameBuffer(GLuint handle, unsigned int width, unsigned int height)
    {
        LM_CORE_ASSERT(!handle, "handle != 0: not default FrameBuffer!")

        m_FrameBuffer = handle;
        m_Description.Height = height;
        m_Description.Width = width;

        m_DefaultFramebuffer = true;
    }

    OpenGLFrameBuffer::~OpenGLFrameBuffer()
    {
        if (m_FrameBuffer != 0 && !m_DefaultFramebuffer)
        {
            glDeleteFramebuffers(1, &m_FrameBuffer);
        }
    }

    void OpenGLFrameBuffer::Resize(unsigned int width, unsigned int height)
    {
        m_Description.Height = height;
        m_Description.Width = width;

        if (m_FrameBuffer)
        {
            // TODO Attachments::Resize
        }

    }

    const FrameBufferDesc&OpenGLFrameBuffer::GetDescription() const
    {
        return m_Description;
    }

    GLuint OpenGLFrameBuffer::GetHandle() const
    {
        return m_FrameBuffer;
    }

    void OpenGLFrameBuffer::Create()
    {
        LM_GL_CALL(glCreateFramebuffers(1, &m_FrameBuffer));

        for (unsigned int i = 0; i < m_Description.ColorAttachments.size(); i++)
        {
            auto* texture = static_cast<OpenGLTexture*>(m_Description.ColorAttachments[i]);
            LM_CORE_ASSERT(texture, "Color attachment texture is null.");
            LM_CORE_ASSERT(EnumHasFlag(texture->GetDescription().Usage,
                TextureUsageFlags::ColorAttachment),
                "Framebuffer color attachment requires ColorAttachment texture usage.");

            LM_GL_CALL(glNamedFramebufferTexture(m_FrameBuffer, GL_COLOR_ATTACHMENT0 + i, texture->GetHandle(), 0));
        }

        if (m_Description.DepthAttachment)
        {
            auto* depth = static_cast<OpenGLTexture*>(m_Description.DepthAttachment);
            LM_CORE_ASSERT(EnumHasFlag(depth->GetDescription().Usage,
                TextureUsageFlags::DepthAttachment),
                "Framebuffer depth attachment requires DepthAttachment texture usage.");

            LM_GL_CALL(glNamedFramebufferTexture(m_FrameBuffer, GL_DEPTH_STENCIL_ATTACHMENT, depth->GetHandle(), 0));
        }

        GLenum status = glCheckNamedFramebufferStatus(m_FrameBuffer, GL_FRAMEBUFFER);

        if (status != GL_FRAMEBUFFER_COMPLETE)
        {
            LM_CORE_ERROR("Framebuffer incomplete");
        }
    }

}
