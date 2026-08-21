#pragma once

#include "../../../RHI/Pipeline/RHIVertexLayout.h"

namespace Lumina
{

    class OpenGLVertexLayout : public RHIVertexLayout
    {
    public:
        explicit OpenGLVertexLayout(const VertexLayoutDesc& desc);
        ~OpenGLVertexLayout() override = default;

        const VertexLayoutDesc& GetDescription() const override;

    private:
        VertexLayoutDesc m_Description;
    };

}