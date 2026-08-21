#pragma once
#include <memory>

namespace Lumina
{

    class RHIBuffer;
    class RHIVertexArray;
    class RHIVertexLayout;
    class RHITexture;
    class RHISampler;
    class RHIShader;
    class RHIShaderProgram;
    class RHIDescriptor;
    class RHIPipelineState;
    class RHIRenderPass;
    class RHIFrameBuffer;
    class RHICommandBuffer;
    class RHICommandQueue;
    class RHIDescriptorLayout;

    struct BufferDesc;
    struct VertexLayoutDesc;
    struct TextureDesc;
    struct SamplerDesc;
    struct ShaderDesc;
    struct ShaderProgramDesc;
    struct PipelineStateDesc;
    struct RenderPassDesc;
    struct FrameBufferDesc;
    struct DescriptorLayoutDesc;

    class RHIDevice
    {
    public:
        virtual ~RHIDevice() = default;

        virtual void WaitIdle() = 0;

        virtual std::shared_ptr<RHIBuffer> CreateBuffer(const BufferDesc& desc) = 0;

        virtual std::shared_ptr<RHIVertexArray> CreateVertexArray() = 0;

        virtual std::shared_ptr<RHIVertexLayout> CreateVertexLayout(const VertexLayoutDesc& desc) = 0;

        virtual std::shared_ptr<RHITexture> CreateTexture(const TextureDesc& desc) = 0;

        virtual std::shared_ptr<RHISampler> CreateSampler(const SamplerDesc& desc) = 0;

        virtual std::shared_ptr<RHIShader> CreateShader(const ShaderDesc& desc) = 0;

        virtual std::shared_ptr<RHIShaderProgram> CreateShaderProgram(const ShaderProgramDesc& desc) = 0;

        virtual std::shared_ptr<RHIDescriptorLayout> CreateDescriptorLayout(const DescriptorLayoutDesc& desc) = 0;

        virtual std::shared_ptr<RHIDescriptor> CreateDescriptor(const std::shared_ptr<RHIDescriptorLayout>& layout) = 0;

        virtual std::shared_ptr<RHIPipelineState> CreatePipelineState(const PipelineStateDesc& desc) = 0;

        virtual std::shared_ptr<RHIRenderPass> CreateRenderPass(const RenderPassDesc&) = 0;

        virtual std::shared_ptr<RHIFrameBuffer> CreateFrameBuffer(const FrameBufferDesc& desc) = 0;

        virtual std::shared_ptr<RHICommandBuffer> CreateCommandBuffer() = 0;

        virtual RHICommandQueue* GetCommandQueue() = 0;
    };

}