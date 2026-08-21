#pragma once

#include "OpenGLCommon.h"
#include "../../../RHI/Core/RHIEnums.h"
#include "../../../../Core/Utilities/Assert/Assert.h"


namespace Lumina
{

    inline GLenum ToOpenGLTextureType(TextureType type)
    {
        switch (type)
        {
            case TextureType::Texture2D:   return GL_TEXTURE_2D;
            case TextureType::TextureCube: return GL_TEXTURE_CUBE_MAP;
            case TextureType::Texture3D:   return GL_TEXTURE_3D;
        }

        LM_CORE_ASSERT(false, "Unknown Texture Type!");
        return GL_NONE;
    }

    struct OpenGLFormat
    {
        GLenum InternalFormat;

        GLenum Format;

        GLenum DataType;
    };

    inline OpenGLFormat ToOpenGLFormat(PixelFormat format)
    {
        switch (format)
        {
            case PixelFormat::RGBA8:
                return {
                    GL_RGBA8,
                    GL_RGBA,
                    GL_UNSIGNED_BYTE
                };

            case PixelFormat::RGBA16F:
                return {
                    GL_RGBA16F,
                    GL_RGBA,
                    GL_HALF_FLOAT
                };

            case PixelFormat::Depth24Stencil8:
                return {
                    GL_DEPTH24_STENCIL8,
                    GL_DEPTH_STENCIL,
                    GL_UNSIGNED_INT_24_8
                };

            default:
                return {
                    GL_RGBA8,
                    GL_RGBA,
                    GL_UNSIGNED_BYTE
                };
        }
    }

    inline GLenum ToOpenGLFilter(FilterMode mode)
    {
        switch (mode)
        {
            case FilterMode::Nearest: return GL_NEAREST;
            case FilterMode::Linear: return GL_LINEAR;
        }

        LM_CORE_ASSERT(false, "Unknown Filter Mode!");
        return GL_NONE;
    }

    inline GLenum ToOpenGLAddress(AddressMode mode)
    {
        switch (mode)
        {
            case AddressMode::Repeat:         return GL_REPEAT;
            case AddressMode::ClampToEdge:    return GL_CLAMP_TO_EDGE;
            case AddressMode::MirroredRepeat: return GL_MIRRORED_REPEAT;
        }

        LM_CORE_ASSERT(false, "Unknown Address Mode!");
        return GL_NONE;
    }

    inline GLenum ToOpenGLShaderStage(ShaderStage stage)
    {
        switch (stage)
        {
            case ShaderStage::Vertex:                  return GL_VERTEX_SHADER;
            case ShaderStage::Fragment:                return GL_FRAGMENT_SHADER;
            case ShaderStage::Geometry:                return GL_GEOMETRY_SHADER;
            case ShaderStage::TessellationControl:     return GL_TESS_CONTROL_SHADER;
            case ShaderStage::TessellationEvaluation:  return GL_TESS_EVALUATION_SHADER;
            case ShaderStage::Compute:                 return GL_COMPUTE_SHADER;
        }

        LM_CORE_ASSERT(false, "Unknown Shader Stage!");
        return GL_NONE;
    }

    inline GLint ToOpenGLComponentCount(VertexFormat type)
    {
        switch (type)
        {
            case VertexFormat::Float:  return 1;
            case VertexFormat::Float2: return 2;
            case VertexFormat::Float3: return 3;
            case VertexFormat::Float4: return 4;

            case VertexFormat::Int:    return 1;
            case VertexFormat::Int2:   return 2;
            case VertexFormat::Int3:   return 3;
            case VertexFormat::Int4:   return 4;

            case VertexFormat::UInt:   return 1;
            case VertexFormat::UInt2:  return 2;
            case VertexFormat::UInt3:  return 3;
            case VertexFormat::UInt4:  return 4;
        }

        LM_CORE_ASSERT(false, "Unknown VertexFormat!");
        return GL_NONE;
    }

    inline GLenum ToOpenGLType(VertexFormat type)
    {
        switch (type)
        {
            case VertexFormat::Float:
            case VertexFormat::Float2:
            case VertexFormat::Float3:
            case VertexFormat::Float4:
                return GL_FLOAT;

            case VertexFormat::Int:
            case VertexFormat::Int2:
            case VertexFormat::Int3:
            case VertexFormat::Int4:
                return GL_INT;

            case VertexFormat::UInt:
            case VertexFormat::UInt2:
            case VertexFormat::UInt3:
            case VertexFormat::UInt4:
                return GL_UNSIGNED_INT;
        }

        LM_CORE_ASSERT(false, "Unknown VertexFormat!");
        return GL_NONE;
    }

    inline bool IsIntegerVertexType(VertexFormat type)
    {
        switch (type)
        {
            case VertexFormat::Int:
            case VertexFormat::Int2:
            case VertexFormat::Int3:
            case VertexFormat::Int4:
                return true;

            default:
                return false;
        }
    }

    inline GLenum ToOpenGLPrimitive(PrimitiveTopology topology)
    {
        switch (topology)
        {
            case PrimitiveTopology::Triangles: return GL_TRIANGLES;
            case PrimitiveTopology::Lines:     return GL_LINES;
            case PrimitiveTopology::Points:    return GL_POINTS;
        }

        LM_CORE_ASSERT(false, "Unknown Primitive Topology!");
        return GL_NONE;
    }
}