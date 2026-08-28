#include "Lumina/Renderer/Backend/OpenGL/Resource/OpenGLTexture.h"
#include "Lumina/Renderer/Backend/OpenGL/Core/OpenGLUtils.h"
#include "Lumina/Renderer/Backend/OpenGL/Debug/OpenGLDebugMacros.h"
#include "Lumina/Core/Utilities/Assert/Assert.h"

namespace Lumina
{

    OpenGLTexture::OpenGLTexture(const TextureDesc& desc)
        : m_Description(desc)
    {
        CreateTexture();
    }

    OpenGLTexture::~OpenGLTexture()
    {
        if (m_Texture != 0)
        {
            glDeleteTextures(1, &m_Texture);
        }
    }

    void OpenGLTexture::CreateTexture()
    {
        LM_CORE_ASSERT(m_Description.Width > 0 && m_Description.Height > 0,
            "Texture dimensions must be greater than zero.");
        LM_CORE_ASSERT(m_Description.MipLevels > 0,
            "Texture must contain at least one mip level.");

        const bool isDepthFormat = m_Description.Format == PixelFormat::Depth24Stencil8;

        if (EnumHasFlag(m_Description.Usage, TextureUsageFlags::ColorAttachment))
        {
            LM_CORE_ASSERT(!isDepthFormat,
                "A depth format cannot be used as a color attachment.");
        }

        if (EnumHasFlag(m_Description.Usage, TextureUsageFlags::DepthAttachment))
        {
            LM_CORE_ASSERT(isDepthFormat,
                "DepthAttachment usage requires a depth format.");
        }

        // OpenGL texture allocation does not bake attachment/sampling usage
        // flags into the object. We still retain and validate those flags here
        // because explicit backends will require the same RHI contract at
        // resource creation time.
        GLenum target = ToOpenGLTextureType(m_Description.Type);

        LM_GL_CALL(glCreateTextures(target, 1, &m_Texture));

        OpenGLFormat format = ToOpenGLFormat(m_Description.Format);

        switch (m_Description.Type)
        {
            case TextureType::Texture2D:
                LM_GL_CALL(glTextureStorage2D(m_Texture, m_Description.MipLevels,
                    format.InternalFormat, m_Description.Width, m_Description.Height));
                break;

            default:
                break;
        }
    }

    const TextureDesc& OpenGLTexture::GetDescription() const
    {
        return m_Description;
    }

    GLuint OpenGLTexture::GetHandle() const
    {
        return m_Texture;
    }

}
