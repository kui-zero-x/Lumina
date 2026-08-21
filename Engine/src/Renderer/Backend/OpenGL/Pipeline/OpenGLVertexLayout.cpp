#include "Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLVertexLayout.h"

namespace Lumina
{

    OpenGLVertexLayout::OpenGLVertexLayout(const VertexLayoutDesc& desc)
        : m_Description(desc)
    {
    }

    const VertexLayoutDesc& OpenGLVertexLayout::GetDescription() const
    {
        return m_Description;
    }

}