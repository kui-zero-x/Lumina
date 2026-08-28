#pragma once

#include "../../../Core/Base.h"

namespace Lumina
{

    enum class VertexFormat
    {
        Float,
        Float2,
        Float3,
        Float4,

        Int,
        Int2,
        Int3,
        Int4,

        UInt,
        UInt2,
        UInt3,
        UInt4
    };

    enum class PixelFormat
    {
        Unknown = 0,

        R8,
        RG8,
        RGB8,
        RGBA8,

        R16F,
        RG16F,
        RGBA16F,

        Depth24Stencil8
    };

    enum class ShaderStage
    {
        None = 0,

        Vertex,
        Fragment,

        Geometry,

        TessellationControl,
        TessellationEvaluation,

        Compute
    };

    enum class BufferUsage
    {
        None = 0,

        Vertex,
        Index,
        Uniform,
        Storage
    };

    enum class TextureType
    {
        Texture2D,
        TextureCube,
        Texture3D
    };

    // Creation capabilities are intentionally separate from ResourceUsage.
    // A texture can support several capabilities while occupying exactly one
    // usage/state at a particular point in a frame.
    enum class TextureUsageFlags : unsigned int
    {
        None            = 0,
        Sampled         = 1 << 0,
        ColorAttachment = 1 << 1,
        DepthAttachment = 1 << 2
    };

    LM_ENABLE_ENUM_FLAGS(TextureUsageFlags);

    // Backend-independent state intent consumed by Render Graph and RHI.
    // Storage and transfer states are deliberately deferred until Lumina has
    // real passes that require those contracts.
    enum class ResourceUsage
    {
        Undefined = 0,
        ColorAttachmentWrite,
        DepthAttachmentWrite,
        ShaderRead,
        Present
    };

    enum class AttachmentLoadOp
    {
        Load,
        Clear,
        DontCare
    };

    enum class AttachmentStoreOp
    {
        Store,
        DontCare
    };

    enum class PrimitiveTopology
    {
        Triangles,
        Lines,
        Points
    };

    enum class FilterMode
    {
        Nearest,
        Linear
    };

    enum class AddressMode
    {
        Repeat,
        MirroredRepeat,
        ClampToEdge,
        ClampToBorder
    };

    enum class DescriptorType
    {
        None = 0,

        UniformBuffer,
        StorageBuffer,

        SampledTexture,
        StorageTexture,

        Sampler,

        CombinedImageSampler
    };

    enum class ShaderStageFlags : unsigned int
    {
        None = 0,

        Vertex      = 1 << 0,
        Fragment    = 1 << 1,
        Geometry    = 1 << 2,
        TessControl = 1 << 3,
        TessEval    = 1 << 4,
        Compute     = 1 << 5,

        AllGraphics =
        Vertex      |
        Fragment    |
        Geometry    |
        TessControl |
        TessEval,

        All = 0xffffffff
    };

    LM_ENABLE_ENUM_FLAGS(ShaderStageFlags);

}
