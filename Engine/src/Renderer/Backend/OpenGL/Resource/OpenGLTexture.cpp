#include "Lumina/Renderer/Backend/OpenGL/Resource/OpenGLTexture.h"
#include "Lumina/Renderer/Backend/OpenGL/Core/OpenGLUtils.h"
#include "Lumina/Renderer/Backend/OpenGL/Debug/OpenGLDebugMacros.h"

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
        GLenum target = ToOpenGLTextureType(m_Description.Type);

        LM_GL_CALL(glCreateTextures(target, 1, &m_Texture));

        OpenGLFormat format = ToOpenGLFormat(m_Description.Format);

        switch (m_Description.Type)
        {
            case TextureType::Texture2D:
                LM_GL_CALL(glTextureStorage2D(m_Texture, 1, format.InternalFormat, m_Description.Width, m_Description.Height));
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