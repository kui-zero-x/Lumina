#pragma once

#include "../../../RHI/RenderTarget/RHIRenderPass.h"

namespace Lumina
{

    class OpenGLRenderPass : public RHIRenderPass
    {
    public:
        explicit OpenGLRenderPass(const RenderPassDesc& desc);
        ~OpenGLRenderPass() override = default;

        void Begin() override;

        void End() override;

        const RenderPassDesc& GetDescription() const override;

    private:
        RenderPassDesc m_Description;
    };

}