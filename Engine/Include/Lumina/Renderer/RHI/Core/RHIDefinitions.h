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

    struct RenderPassDesc
    {
        bool ClearColor = true;

        bool ClearDepth = true;

        float ClearColorValue[4] =
        {
            0.0f,
            0.0f,
            0.0f,
            1.0f
        };

        float ClearDepthValue = 1.0f;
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
