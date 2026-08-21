#pragma once

#include "../../../RHI/Pipeline/RHIVertexArray.h"
#include "../Core/OpenGLCommon.h"

namespace Lumina
{

    class OpenGLVertexArray : public RHIVertexArray
    {
    public:
        OpenGLVertexArray();
        ~OpenGLVertexArray() override;

        void SetVertexLayout(RHIVertexLayout* layout) override;
        void SetVertexBuffer(RHIBuffer* vertexBuffer) override;
        void SetIndexBuffer(RHIBuffer* indexBuffer) override;

        RHIVertexLayout* GetVertexLayout() const override;
        RHIBuffer* GetVertexBuffer() const override;
        RHIBuffer* GetIndexBuffer() const override;

        GLuint GetHandle() const;

    private:
        void ConfigureVertexLayout();

    private:
        GLuint m_VertexArray = 0;

        RHIVertexLayout* m_VertexLayout = nullptr;
        RHIBuffer* m_VertexBuffer = nullptr;
        RHIBuffer* m_IndexBuffer = nullptr;
    };

}