#include "Lumina/Renderer/Backend/OpenGL/Command/OpenGLCommandBuffer.h"
#include "Lumina/Renderer/Backend/OpenGL/RenderTarget/OpenGLRenderPass.h"
#include "Lumina/Renderer/Backend/OpenGL/RenderTarget/OpenGLFrameBuffer.h"
#include "Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLPipelineState.h"
#include "Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLDescriptor.h"
#include "Lumina/Renderer/Backend/OpenGL/Resource/OpenGLBuffer.h"
#include "Lumina/Renderer/Backend/OpenGL/Debug/OpenGLDebugMacros.h"
#include "Lumina/Renderer/Backend/OpenGL/Core/OpenGLUtils.h"
#include "Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLVertexArray.h"
#include "Lumina/Core/Utilities/Assert/Assert.h"

namespace Lumina
{

	void OpenGLCommandBuffer::Begin()
	{
        m_CurrentRenderPass = nullptr;
        m_CurrentVertexArray = nullptr;
        m_CurrentPipelineState = nullptr;
        m_CurrentDescriptor.reset();
	}

	void OpenGLCommandBuffer::End()
	{
        if (m_CurrentRenderPass)
        {
            EndRenderPass();
        }

        m_CurrentVertexArray = nullptr;
        m_CurrentPipelineState = nullptr;
        m_CurrentDescriptor.reset();
	}

    void OpenGLCommandBuffer::BeginRenderPass(const RenderPassBeginInfo& beginInfo)
    {
        LM_CORE_ASSERT(beginInfo.RenderPass, "RenderPass is null.");
        LM_CORE_ASSERT(beginInfo.Target, "RenderPass target is null.");
        LM_CORE_ASSERT(!m_CurrentRenderPass, "A RenderPass is already active.");

        auto* pass = static_cast<OpenGLRenderPass*>(beginInfo.RenderPass);
        auto* framebuffer = static_cast<OpenGLFrameBuffer*>(beginInfo.Target);
        const RenderPassDesc& passDesc = pass->GetDescription();
        const FrameBufferDesc& framebufferDesc = framebuffer->GetDescription();

        LM_GL_CALL(glBindFramebuffer(GL_FRAMEBUFFER, framebuffer->GetHandle()));
        LM_GL_CALL(glViewport(0, 0, framebufferDesc.Width, framebufferDesc.Height));

        GLbitfield clearMask = 0;

        if (passDesc.ColorAttachment.LoadOp == AttachmentLoadOp::Clear)
        {
            const float* clearColor = passDesc.ColorAttachment.ClearColorValue;
            LM_GL_CALL(glClearColor(clearColor[0], clearColor[1], clearColor[2], clearColor[3]));
            clearMask |= GL_COLOR_BUFFER_BIT;
        }

        if (passDesc.DepthAttachment.LoadOp == AttachmentLoadOp::Clear)
        {
            LM_GL_CALL(glClearDepth(passDesc.DepthAttachment.ClearDepthValue));
            clearMask |= GL_DEPTH_BUFFER_BIT;
        }

        if (clearMask != 0)
            LM_GL_CALL(glClear(clearMask));

        m_CurrentRenderPass = pass;
    }

    void OpenGLCommandBuffer::EndRenderPass()
    {
        // OpenGL is allowed to preserve attachments whose StoreOp is DontCare.
        // We intentionally avoid glInvalidateFramebuffer here until profiling
        // demonstrates that the hint is useful for the reference backend.
        if (m_CurrentRenderPass)
            m_CurrentRenderPass = nullptr;
    }

    void OpenGLCommandBuffer::ResourceBarrier(std::span<const ResourceBarrierDesc> barriers)
    {
        LM_CORE_ASSERT(!m_CurrentRenderPass,
            "Resource barriers must be emitted between render passes.");

        for (const ResourceBarrierDesc& barrier : barriers)
        {
            LM_CORE_ASSERT(barrier.Target, "Resource barrier target is null.");
            LM_CORE_ASSERT(barrier.After != ResourceUsage::Undefined,
                "A resource cannot transition back to Undefined usage.");

            if (barrier.Before == barrier.After)
                continue;

            // OpenGL preserves command issue order for the usages currently in
            // Lumina v1-M4. A completed framebuffer write is visible to a later
            // texture fetch in a different render pass, so adding
            // glMemoryBarrier here would not provide the Vulkan-style state
            // transition that the RHI contract describes. Future incoherent
            // Storage/Image usages must add their precise GL barrier bits when
            // those usages enter the public contract.
        }
    }

    void OpenGLCommandBuffer::BindPipeline(RHIPipelineState* pipeline)
    {
        LM_CORE_ASSERT(pipeline, "PipelineState is null.");

        auto* glPipeline = static_cast<OpenGLPipelineState*>(pipeline);

        LM_GL_CALL(glUseProgram(glPipeline->GetProgram()));

        m_CurrentPipelineState = glPipeline;
    }

    void OpenGLCommandBuffer::BindVertexArray(RHIVertexArray* vertexArray)
    {
        auto* glVertexArray = static_cast<OpenGLVertexArray*>(vertexArray);

        LM_GL_CALL(glBindVertexArray(glVertexArray->GetHandle()));

        m_CurrentVertexArray = glVertexArray;
    }

    void OpenGLCommandBuffer::BindDescriptor(const std::shared_ptr<RHIDescriptor>& descriptor)
    {
        LM_CORE_ASSERT(descriptor, "Descriptor is null.");

        auto glDescriptor = std::static_pointer_cast<OpenGLDescriptor>(descriptor);
        glDescriptor->BindResources();

        m_CurrentDescriptor = descriptor;
    }

    void OpenGLCommandBuffer::Draw(unsigned int vertexCount)
    {

        LM_CORE_ASSERT(m_CurrentPipelineState, "Draw requires a bound PipelineState.");
        LM_CORE_ASSERT(m_CurrentVertexArray, "Draw requires a bound VertexArray.");

        auto* pipeline = static_cast<OpenGLPipelineState*>(m_CurrentPipelineState);
        const GLenum topology = ToOpenGLPrimitive(pipeline->GetDescription().Topology);

        LM_GL_CALL(glDrawArrays(
            topology,      // mode
            0,             // first
            vertexCount)); // count
    }

    void OpenGLCommandBuffer::DrawIndexed(unsigned int indexCount)
    {
        LM_CORE_ASSERT(m_CurrentPipelineState, "Draw requires a bound PipelineState.");
        LM_CORE_ASSERT(m_CurrentVertexArray, "Draw requires a bound VertexArray.");

        auto* pipeline = static_cast<OpenGLPipelineState*>(m_CurrentPipelineState);
        const GLenum topology = ToOpenGLPrimitive(pipeline->GetDescription().Topology);

        LM_GL_CALL(glDrawElements(
            topology,        // mode
            indexCount,      // count
            GL_UNSIGNED_INT, // type -> Index Buffer 元素类型
            nullptr));       // indices -> Index Buffer 中的字节偏移量（从哪个偏移开始绘制, nullptr代表从头开始）
    }

}
