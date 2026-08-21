#pragma once

#include "../../../RHI/Pipeline/RHIShaderProgram.h"

#include "../Core/OpenGLCommon.h"

namespace Lumina
{

    class OpenGLShader;

    class OpenGLShaderProgram : public RHIShaderProgram
    {
    public:
        explicit OpenGLShaderProgram(const ShaderProgramDesc& desc);
        ~OpenGLShaderProgram() override;

        const ShaderProgramDesc& GetDescription() const override;

        GLuint GetHandle() const;

    private:
        bool Link();

    private:
        ShaderProgramDesc m_Description;

        GLuint m_Program = 0;
    };

}