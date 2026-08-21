#pragma once

#include "../../../RHI/RenderTarget/RHISwapChain.h"

#include <memory>

namespace Lumina
{

    class OpenGLFrameBuffer;

    class OpenGLSwapChain : public RHISwapChain
    {
    public:
        explicit OpenGLSwapChain(const SwapChainDesc& desc);
        ~OpenGLSwapChain() override;

        void Present() override;

        void Resize(unsigned int width, unsigned int height) override;

        RHIFrameBuffer* GetBackBuffer() override;

        const SwapChainDesc& GetDescription() const override;

    private:
        void CreateBackBuffer();

    private:
        SwapChainDesc m_Description;

        std::unique_ptr<OpenGLFrameBuffer> m_BackBuffer;
    };

}