#pragma once

#include "../../../RHI/Command/RHICommandBuffer.h"
#include "../Core/OpenGLCommon.h"

namespace Lumina
{

    class OpenGLRenderPass;
    class OpenGLVertexArray;
    class OpenGLPipelineState;

    class OpenGLCommandBuffer : public RHICommandBuffer
    {
    public:
        OpenGLCommandBuffer() = default;
        ~OpenGLCommandBuffer() override = default;

        void Begin() override;

        void End() override;

        void BeginRenderPass(const RenderPassBeginInfo& beginInfo) override;

        void EndRenderPass() override;

        void ResourceBarrier(std::span<const ResourceBarrierDesc> barriers) override;

        void BindPipeline(RHIPipelineState* pipeline) override;

        void BindVertexArray(RHIVertexArray* vertexArray) override;

        void BindDescriptor(const std::shared_ptr<RHIDescriptor>& descriptor) override;

        void Draw(unsigned int vertexCount) override;

        void DrawIndexed(unsigned int indexCount) override;

    private:
        std::shared_ptr<RHIDescriptor> m_CurrentDescriptor;

        OpenGLRenderPass* m_CurrentRenderPass = nullptr;
        OpenGLVertexArray* m_CurrentVertexArray = nullptr;
        OpenGLPipelineState* m_CurrentPipelineState = nullptr;
    };

}
