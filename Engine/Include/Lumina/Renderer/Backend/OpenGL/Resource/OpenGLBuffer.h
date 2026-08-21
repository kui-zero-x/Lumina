#pragma once

#include "../../../RHI/Resource/RHIBuffer.h"
#include "../Core/OpenGLCommon.h"

namespace Lumina
{

    class OpenGLBuffer : public RHIBuffer
    {
    public:
        explicit OpenGLBuffer(const BufferDesc& desc);
        ~OpenGLBuffer() override;

        const BufferDesc& GetDescription() const override;

        GLuint GetHandle() const;

    private:
        BufferDesc m_Description;

        GLuint m_Buffer = 0;
    };

}