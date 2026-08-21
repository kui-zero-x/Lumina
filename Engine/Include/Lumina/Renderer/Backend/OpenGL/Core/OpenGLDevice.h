#pragma once

#include "../../../RHI/Core/RHIDevice.h"

namespace Lumina
{

    class OpenGLCommandQueue;

    class OpenGLDevice : public RHIDevice
    {
    public:
        OpenGLDevice();
        ~OpenGLDevice() override;

        void WaitIdle() override;

        std::shared_ptr<RHIBuffer> CreateBuffer(const BufferDesc& desc) override;

        std::shared_ptr<RHIVertexArray> CreateVertexArray() override;

        std::shared_ptr<RHIVertexLayout> CreateVertexLayout(const VertexLayoutDesc& desc) override;

        std::shared_ptr<RHITexture> CreateTexture(const TextureDesc& desc) override;

        std::shared_ptr<RHISampler> CreateSampler(const SamplerDesc& desc) override;

        std::shared_ptr<RHIShader> CreateShader(const ShaderDesc& desc) override;

        std::shared_ptr<RHIShaderProgram> CreateShaderProgram(const ShaderProgramDesc& desc) override;

        std::shared_ptr<RHIDescriptorLayout> CreateDescriptorLayout(const DescriptorLayoutDesc& desc) override;

        std::shared_ptr<RHIDescriptor> CreateDescriptor(const std::shared_ptr<RHIDescriptorLayout>& layout) override;

        std::shared_ptr<RHIPipelineState> CreatePipelineState(const PipelineStateDesc& desc) override;

        std::shared_ptr<RHIRenderPass> CreateRenderPass(const RenderPassDesc&) override;

        std::shared_ptr<RHIFrameBuffer> CreateFrameBuffer(const FrameBufferDesc& desc) override;

        std::shared_ptr<RHICommandBuffer> CreateCommandBuffer() override;

        RHICommandQueue* GetCommandQueue() override;

    private:
        std::unique_ptr<OpenGLCommandQueue> m_CommandQueue;
    };

}