#pragma once

#include "../../../RHI/Resource/RHITexture.h"
#include "../Core/OpenGLCommon.h"

namespace Lumina
{

    class OpenGLTexture : public RHITexture
    {
    public:
        explicit OpenGLTexture(const TextureDesc& desc);
        ~OpenGLTexture() override;

        const TextureDesc& GetDescription() const override;

        GLuint GetHandle() const;

    private:
        void CreateTexture();

    private:
        TextureDesc m_Description;

        GLuint m_Texture = 0;
    };

}