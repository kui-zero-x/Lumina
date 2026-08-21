#pragma once

#include "../../../RHI/Resource/RHISampler.h"
#include "../Core/OpenGLCommon.h"

namespace Lumina
{

    class OpenGLSampler : public RHISampler
    {
    public:
        explicit OpenGLSampler(const SamplerDesc& desc);
        ~OpenGLSampler() override;

        const SamplerDesc& GetDescription() const override;

        GLuint GetHandle() const;

    private:
        SamplerDesc m_Description;

        GLuint m_Sampler = 0;
    };

}