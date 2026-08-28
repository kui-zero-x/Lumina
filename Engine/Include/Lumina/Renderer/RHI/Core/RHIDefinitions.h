#pragma once

#include "RHIEnums.h"
#include <cstdint>
#include <string>
#include <vector>
#include <filesystem>

namespace Lumina
{

    class RHIVertexLayout;
    class RHIShaderProgram;
    class RHIShader;
    class RHITexture;
    class RHIFrameBuffer;
    class RHIRenderPass;
    class Resource;
    class DescriptorBinding;

    struct VertexAttribute
    {
        unsigned int Location = 0;

        VertexFormat Format = VertexFormat::Float3;

        unsigned int Offset = 0;
    };

    struct VertexLayoutDesc
    {
        std::vector<VertexAttribute> Attributes;

        unsigned int Stride = 0;
    };

    struct BufferDesc
    {
        void* initialData = nullptr;

        std::uint64_t Size = 0;

        BufferUsage Usage = BufferUsage::None;
    };

    struct TextureDesc
    {
        unsigned int Width = 1;

        unsigned int Height = 1;

        unsigned int MipLevels = 1;

        PixelFormat Format = PixelFormat::RGBA8;

        TextureType Type = TextureType::Texture2D;

        TextureUsageFlags Usage = TextureUsageFlags::None;
    };

    struct SamplerDesc
    {
        FilterMode MinFilter = FilterMode::Linear;

        FilterMode MagFilter = FilterMode::Linear;


        AddressMode AddressU = AddressMode::Repeat;

        AddressMode AddressV = AddressMode::Repeat;

        AddressMode AddressW = AddressMode::Repeat;
    };

    struct ShaderDesc
    {
        ShaderStage Stage = ShaderStage::Vertex;

        std::filesystem::path Filepath;

        std::string Source;
    };

    struct ShaderProgramDesc
    {
        RHIShader* VertexShader = nullptr;

        RHIShader* FragmentShader = nullptr;
    };

    struct PipelineStateDesc
    {
        RHIShaderProgram* ShaderProgram = nullptr;

        PrimitiveTopology Topology = PrimitiveTopology::Triangles;
    };

    struct ColorAttachmentOperations
    {
        AttachmentLoadOp LoadOp = AttachmentLoadOp::Clear;

        AttachmentStoreOp StoreOp = AttachmentStoreOp::Store;

        float ClearColorValue[4] =
        {
            0.0f,
            0.0f,
            0.0f,
            1.0f
        };
    };

    struct DepthAttachmentOperations
    {
        AttachmentLoadOp LoadOp = AttachmentLoadOp::Clear;

        AttachmentStoreOp StoreOp = AttachmentStoreOp::Store;

        float ClearDepthValue = 1.0f;
    };

    struct RenderPassDesc
    {
        ColorAttachmentOperations ColorAttachment;

        DepthAttachmentOperations DepthAttachment;
    };

    struct ResourceBarrierDesc
    {
        // The caller retains ownership. The referenced resource only needs to
        // remain alive while the command buffer consumes this barrier batch.
        Resource* Target = nullptr;

        ResourceUsage Before = ResourceUsage::Undefined;

        ResourceUsage After = ResourceUsage::Undefined;
    };

    struct RenderPassBeginInfo
    {
        RHIRenderPass* RenderPass = nullptr;

        RHIFrameBuffer* Target = nullptr;
    };

    struct FrameBufferDesc
    {
        unsigned int Width = 1;

        unsigned int Height = 1;

        std::vector<RHITexture*> ColorAttachments;

        RHITexture* DepthAttachment = nullptr;
    };

    struct SwapChainDesc
    {
        void* WindowHandle = nullptr;

        unsigned int Width = 1280;

        unsigned int Height = 720;
    };

    struct DescriptorBinding
    {
        unsigned int Binding = 0;

        DescriptorType Type;

        unsigned int Count = 1;

        ShaderStageFlags StageFlags = ShaderStageFlags::All;
    };

    struct DescriptorLayoutDesc
    {
        std::vector<DescriptorBinding> Bindings;
    };

}
