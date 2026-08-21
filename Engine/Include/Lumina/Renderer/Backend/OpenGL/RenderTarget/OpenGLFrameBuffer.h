#pragma once

#include "../../../RHI/RenderTarget/RHIFrameBuffer.h"
#include "../Core/OpenGLCommon.h"

namespace Lumina
{

    class OpenGLFrameBuffer : public RHIFrameBuffer
    {
    public:
        explicit OpenGLFrameBuffer(const FrameBufferDesc& desc);
        OpenGLFrameBuffer(GLuint defaultFramebufferHandle, unsigned int windowWidth, unsigned int windowHeight);

        ~OpenGLFrameBuffer() override;

        void Bind() override;

        void Unbind() override;

        void Resize(unsigned int width, unsigned int height) override;

        const FrameBufferDesc& GetDescription() const override;

        GLuint GetHandle() const;

    private:
        void Create();

    private:
        FrameBufferDesc m_Description;

        GLuint m_FrameBuffer = 0;

        bool m_DefaultFramebuffer = false;
    };

}