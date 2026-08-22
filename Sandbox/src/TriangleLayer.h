#pragma once

#include "Lumina/Core/Layer/Layer.h"
#include <memory>

namespace Lumina
{

    class RHIBuffer;
    class RHIVertexLayout;
    class RHIVertexArray;
    class RHIShader;
    class RHIShaderProgram;
    class RHIPipelineState;
    class RHIRenderPass;

    class Event;

    class TriangleLayer : public Layer
    {
    public:
        TriangleLayer();
        ~TriangleLayer() override = default;

        void OnUpdate(float dt) override;

        void OnEvent(Event& event);

    private:
        std::shared_ptr<RHIBuffer>        m_VertexBuffer;
        std::shared_ptr<RHIVertexLayout>  m_VertexLayout;
        std::shared_ptr<RHIVertexArray>   m_VertexArray;
                                          
        std::shared_ptr<RHIShader>        m_VertexShader;
        std::shared_ptr<RHIShader>        m_FragmentShader;
        std::shared_ptr<RHIShaderProgram> m_ShaderProgram;

        std::shared_ptr<RHIPipelineState> m_PipelineState;

        std::shared_ptr<RHIRenderPass>    m_RenderPass;
    };

}
