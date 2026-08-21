#pragma once

#include "../../../RHI/Pipeline/RHIShader.h"
#include "../Core/OpenGLCommon.h"

namespace Lumina
{

    class OpenGLShader : public RHIShader
    {
    public:
        explicit OpenGLShader(const ShaderDesc& desc);
        ~OpenGLShader() override;

        const ShaderDesc& GetDescription() const override;

        GLuint GetHandle() const;

    private:
        bool Compile();

    private:
        ShaderDesc m_Description;

        GLuint m_Shader = 0;
    };

}