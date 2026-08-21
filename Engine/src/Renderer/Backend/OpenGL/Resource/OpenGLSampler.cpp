#include "Lumina/Renderer/Backend/OpenGL/Resource/OpenGLSampler.h"
#include "Lumina/Renderer/Backend/OpenGL//Core/OpenGLUtils.h"
#include "Lumina/Renderer/Backend/OpenGL/Debug/OpenGLDebugMacros.h"

namespace Lumina
{

    OpenGLSampler::OpenGLSampler(const SamplerDesc& desc)
        : m_Description(desc)
    {
        LM_GL_CALL(glCreateSamplers(1, &m_Sampler));

        LM_GL_CALL(glSamplerParameteri(m_Sampler, GL_TEXTURE_MIN_FILTER, ToOpenGLFilter(desc.MinFilter)));

        LM_GL_CALL(glSamplerParameteri(m_Sampler, GL_TEXTURE_MAG_FILTER, ToOpenGLFilter(desc.MagFilter)));

        LM_GL_CALL(glSamplerParameteri(m_Sampler, GL_TEXTURE_WRAP_S, ToOpenGLAddress(desc.AddressU)));

        LM_GL_CALL(glSamplerParameteri(m_Sampler, GL_TEXTURE_WRAP_T, ToOpenGLAddress(desc.AddressV)));

        LM_GL_CALL(glSamplerParameteri(m_Sampler, GL_TEXTURE_WRAP_R, ToOpenGLAddress(desc.AddressW)));
    }

    OpenGLSampler::~OpenGLSampler()
    {
        if (m_Sampler != 0)
        {
            glDeleteSamplers(1, &m_Sampler);
        }
    }

    const SamplerDesc& OpenGLSampler::GetDescription() const
    {
        return m_Description;
    }

    GLuint OpenGLSampler::GetHandle() const
    {
        return m_Sampler;
    }

}