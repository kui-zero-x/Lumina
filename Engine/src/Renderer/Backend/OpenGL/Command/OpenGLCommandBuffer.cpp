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

        if (passDesc.ClearColor)
        {
            LM_GL_CALL(glClearColor(passDesc.ClearColorValue[0], passDesc.ClearColorValue[1],
                passDesc.ClearColorValue[2], passDesc.ClearColorValue[3]));
            clearMask |= GL_COLOR_BUFFER_BIT;
        }

        if (passDesc.ClearDepth)
        {
            LM_GL_CALL(glClearDepth(passDesc.ClearDepthValue));
            clearMask |= GL_DEPTH_BUFFER_BIT;
        }

        if (clearMask != 0)
            LM_GL_CALL(glClear(clearMask));

        m_CurrentRenderPass = pass;
    }

    void OpenGLCommandBuffer::EndRenderPass()
    {
        if (m_CurrentRenderPass)
            m_CurrentRenderPass = nullptr;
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
