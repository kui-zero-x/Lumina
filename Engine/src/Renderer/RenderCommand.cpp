#include "Lumina/Renderer/RenderCommand.h"
#include "Lumina/Renderer/RendererContext.h"
#include "Lumina/Renderer/RHI/Core/RHIDevice.h"
#include "Lumina/Renderer/RHI/Command/RHICommandBuffer.h"
#include "Lumina/Renderer/RHI/Command/RHICommandQueue.h"

namespace Lumina
{

    std::shared_ptr<RHICommandBuffer> RenderCommand::s_CommandBuffer;

    void RenderCommand::Init()
    {
        s_CommandBuffer = RendererContext::GetDevice()->CreateCommandBuffer();
    }

    void RenderCommand::Shutdown()
    {
        s_CommandBuffer.reset();
    }

    void RenderCommand::Begin()
    {
        s_CommandBuffer->Begin();
    }

    void RenderCommand::End()
    {
        s_CommandBuffer->End();
    }

    void RenderCommand::BeginRenderPass(const RenderPassBeginInfo& beginInfo)
    {
        s_CommandBuffer->BeginRenderPass(beginInfo);
    }

    void RenderCommand::EndRenderPass()
    {
        s_CommandBuffer->EndRenderPass();
    }

    void RenderCommand::Submit()
    {
        RendererContext::GetDevice()->GetCommandQueue()->Submit(s_CommandBuffer.get());
    }

    void RenderCommand::BindPipeline(RHIPipelineState* pipeline)
    {
        s_CommandBuffer->BindPipeline(pipeline);
    }

    void RenderCommand::BindVertexArray(RHIVertexArray* vertexArray)
    {
        s_CommandBuffer->BindVertexArray(vertexArray);
    }

    void RenderCommand::BindDescriptor(const std::shared_ptr<RHIDescriptor>& descriptor)
    {
        s_CommandBuffer->BindDescriptor(descriptor);
    }

    void RenderCommand::Draw(unsigned int vertexCount)
    {
        s_CommandBuffer->Draw(vertexCount);
    }

    void RenderCommand::DrawIndexed(unsigned int indexCount)
    {
        s_CommandBuffer->DrawIndexed(indexCount);
    }

}
