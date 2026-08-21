#pragma once

#include "../../../RHI/Pipeline/RHIPipelineState.h"
#include "../Core/OpenGLCommon.h"

namespace Lumina
{

    class OpenGLPipelineState : public RHIPipelineState
    {
    public:
        explicit OpenGLPipelineState(const PipelineStateDesc& desc);
        ~OpenGLPipelineState() override = default;

        const PipelineStateDesc& GetDescription() const override;

        GLuint GetProgram() const;

    private:
        PipelineStateDesc m_Description;
    };

}