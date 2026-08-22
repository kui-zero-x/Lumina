#pragma once

#include "RHI/Core/RHIDefinitions.h"
#include <memory>

namespace Lumina
{

    class RHICommandBuffer;
    class RHIPipelineState;
    class RHIBuffer;
    class RHIDescriptor;
    class RHIRenderPass;
    class RHIFrameBuffer;
    class RHIVertexArray;

    class RenderCommand
    {
    public:
        static void Init();

        static void Shutdown();

        static void Begin();

        static void End();

        static void BeginRenderPass(const RenderPassBeginInfo& beginInfo);

        static void EndRenderPass();

        static void Submit();

        static void BindPipeline(RHIPipelineState* pipeline);

        static void BindVertexArray(RHIVertexArray* vertexArray);

        static void BindDescriptor(const std::shared_ptr<RHIDescriptor>& descriptor);

        static void Draw(unsigned int vertexCount);

        static void DrawIndexed(unsigned int indexCount);

    private:
        static std::shared_ptr<RHICommandBuffer> s_CommandBuffer;
    };

}
