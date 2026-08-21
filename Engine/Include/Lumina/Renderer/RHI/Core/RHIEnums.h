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
