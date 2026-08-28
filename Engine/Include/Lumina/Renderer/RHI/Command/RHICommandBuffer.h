#pragma once
#include "../Core/RHIDefinitions.h"
#include <memory>
#include <span>

namespace Lumina
{

    class RHIPipelineState;
    class RHIBuffer;
    class RHIDescriptor;
    class RHIRenderPass;
    class RHIFrameBuffer;
    class RHIVertexArray;

    class RHICommandBuffer
    {
    public:
        virtual ~RHICommandBuffer() = default;

        virtual void Begin() = 0;

        virtual void End() = 0;

        virtual void BeginRenderPass(const RenderPassBeginInfo& beginInfo) = 0;

        virtual void EndRenderPass() = 0;

        virtual void ResourceBarrier(std::span<const ResourceBarrierDesc> barriers) = 0;

        virtual void BindPipeline(RHIPipelineState* pipeline) = 0;

        virtual void BindVertexArray(RHIVertexArray* vertexArray) = 0;

        virtual void BindDescriptor(const std::shared_ptr<RHIDescriptor>& descriptor) = 0;

        virtual void Draw(unsigned int vertexCount) = 0;

        virtual void DrawIndexed(unsigned int indexCount) = 0;
    };

}
