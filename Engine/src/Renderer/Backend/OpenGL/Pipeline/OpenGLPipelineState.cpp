#include "Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLPipelineState.h"
#include "Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLShaderProgram.h"
#include "Lumina/Core/Utilities/Assert/Assert.h"

namespace Lumina
{

    OpenGLPipelineState::OpenGLPipelineState(const PipelineStateDesc& desc)
        : m_Description(desc)
    {
        LM_CORE_ASSERT(m_Description.ShaderProgram, "PipelineState requires a ShaderProgram.");
    }

    const PipelineStateDesc& OpenGLPipelineState::GetDescription() const
    {
        return m_Description;
    }

    GLuint OpenGLPipelineState::GetProgram() const
    {
        auto* program = static_cast<OpenGLShaderProgram*>(m_Description.ShaderProgram);

        return program ? program->GetHandle() : 0;
    }

}