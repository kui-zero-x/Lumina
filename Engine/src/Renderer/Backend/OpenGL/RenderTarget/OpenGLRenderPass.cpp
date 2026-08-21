#include "Lumina/Renderer/Backend/OpenGL/RenderTarget/OpenGLRenderPass.h"
#include "Lumina/Renderer/Backend/OpenGL/RenderTarget/OpenGLFrameBuffer.h"


namespace Lumina
{

    OpenGLRenderPass::OpenGLRenderPass(const RenderPassDesc& desc)
        : m_Description(desc)
    {
    }

    void OpenGLRenderPass::Begin()
    {
        glViewport(0, 0, m_Description.Target->GetDescription().Width, m_Description.Target->GetDescription().Height);

        auto* framebuffer = static_cast<OpenGLFrameBuffer*>(m_Description.Target);

        if (framebuffer)
        {
            framebuffer->Bind();
        }

        GLbitfield clearMask = 0;

        if (m_Description.ClearColor)
        {
            glClearColor(
                m_Description.ClearColorValue[0],
                m_Description.ClearColorValue[1],
                m_Description.ClearColorValue[2],
                m_Description.ClearColorValue[3]
            );

            clearMask |= GL_COLOR_BUFFER_BIT;
        }

        if (m_Description.ClearDepth)
        {
            glClearDepth(m_Description.ClearDepthValue);

            clearMask |= GL_DEPTH_BUFFER_BIT;
        }

        if (clearMask != 0)
        {
            glClear(clearMask);
        }
    }

    void OpenGLRenderPass::End()
    {
    }

    const RenderPassDesc& OpenGLRenderPass::GetDescription() const
    {
        return m_Description;
    }

}