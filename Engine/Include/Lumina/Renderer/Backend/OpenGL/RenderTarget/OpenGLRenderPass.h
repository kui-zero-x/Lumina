#pragma once

#include "../../../RHI/RenderTarget/RHIRenderPass.h"

namespace Lumina
{

    class OpenGLRenderPass : public RHIRenderPass
    {
    public:
        explicit OpenGLRenderPass(const RenderPassDesc& desc);
        ~OpenGLRenderPass() override = default;

        const RenderPassDesc& GetDescription() const override;

    private:
        RenderPassDesc m_Description;
    };

}
