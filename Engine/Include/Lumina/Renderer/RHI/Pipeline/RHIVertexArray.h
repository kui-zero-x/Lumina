#pragma once

namespace Lumina
{

    class RHIBuffer;
    class RHIVertexLayout;

    class RHIVertexArray
    {
    public:
        virtual ~RHIVertexArray() = default;

        virtual void SetVertexLayout(RHIVertexLayout* layout) = 0;
        virtual void SetVertexBuffer(RHIBuffer* vertexBuffer) = 0;
        virtual void SetIndexBuffer(RHIBuffer* indexBuffer) = 0;

        virtual RHIVertexLayout* GetVertexLayout() const = 0;
        virtual RHIBuffer* GetVertexBuffer() const = 0;
        virtual RHIBuffer* GetIndexBuffer() const = 0;
    };

}