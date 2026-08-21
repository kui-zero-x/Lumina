#include "Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLVertexArray.h"
#include "Lumina/Renderer/Backend/OpenGL/Debug/OpenGLDebugMacros.h"
#include "Lumina/Renderer/Backend/OpenGL/Resource/OpenGLBuffer.h"
#include "Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLVertexLayout.h"
#include "Lumina/Renderer/Backend/OpenGL/Resource/OpenGLBuffer.h"
#include "Lumina/Renderer/Backend/OpenGL/Core/OpenGLUtils.h"

namespace Lumina
{

    OpenGLVertexArray::OpenGLVertexArray()
    {
        LM_GL_CALL(glCreateVertexArrays(1, &m_VertexArray));
    }

    OpenGLVertexArray::~OpenGLVertexArray()
    {
        if (m_VertexArray != 0)
        {
            glDeleteVertexArrays(1, &m_VertexArray);
        }
    }

    void OpenGLVertexArray::SetVertexBuffer(
        RHIBuffer* vertexBuffer)
    {
        m_VertexBuffer = vertexBuffer;

        if (!m_VertexBuffer)
            return;

        auto* buffer = static_cast<OpenGLBuffer*>(m_VertexBuffer);

        const GLsizei stride =
            m_VertexLayout
            ? static_cast<GLsizei>(m_VertexLayout->GetDescription().Stride)
            : 0;

        LM_GL_CALL(
            glVertexArrayVertexBuffer( // 把一个 Vertex Buffer 绑定到 VAO 的某个 Vertex Buffer Binding Slot
                m_VertexArray,
                0,                   // VAO 内部的 Vertex Buffer Binding 槽位
                buffer->GetHandle(), // VBO 的 ID
                0,                   // 从 VBO 的哪个字节开始读取
                stride               // 每个顶点之间相隔多少字节
            )
        );

        ConfigureVertexLayout();
    }

    void OpenGLVertexArray::SetIndexBuffer(
        RHIBuffer* indexBuffer)
    {
        m_IndexBuffer = indexBuffer;

        if (!m_IndexBuffer)
            return;

        auto* buffer =
            static_cast<OpenGLBuffer*>(m_IndexBuffer);

        LM_GL_CALL(
            glVertexArrayElementBuffer(
                m_VertexArray,
                buffer->GetHandle()
            )
        );
    }

    void OpenGLVertexArray::SetVertexLayout(
        RHIVertexLayout* layout)
    {
        m_VertexLayout = layout;

        ConfigureVertexLayout();
    }

    RHIVertexLayout* OpenGLVertexArray::GetVertexLayout() const
    {
        return m_VertexLayout;
    }

    RHIBuffer* OpenGLVertexArray::GetVertexBuffer() const
    {
        return m_VertexBuffer;
    }

    RHIBuffer* OpenGLVertexArray::GetIndexBuffer() const
    {
        return m_IndexBuffer;
    }

    GLuint OpenGLVertexArray::GetHandle() const
    {
        return m_VertexArray;
    }

    void OpenGLVertexArray::ConfigureVertexLayout()
    {
        if (!m_VertexLayout || !m_VertexBuffer)
            return;

        auto* buffer =
            static_cast<OpenGLBuffer*>(m_VertexBuffer);

        const auto& desc =
            m_VertexLayout->GetDescription();

        LM_GL_CALL(
            glVertexArrayVertexBuffer(
                m_VertexArray,
                0,
                buffer->GetHandle(),
                0,
                static_cast<GLsizei>(desc.Stride)
            )
        );

        for (const auto& attribute : desc.Attributes)
        {
            const GLuint location =
                static_cast<GLuint>(attribute.Location);

            const GLint componentCount =
                ToOpenGLComponentCount(attribute.Format);

            const GLenum type =
                ToOpenGLType(attribute.Format);

            LM_GL_CALL(
                glEnableVertexArrayAttrib( // 开启 VAO 中指定的 Vertex Attribute
                    m_VertexArray,
                    location         // Attribute 的 location
                )
            );

            LM_GL_CALL(
                glVertexArrayAttribFormat( // 告诉 VAO：某个 Vertex Attribute 的数据，在一个 Vertex 里面应该怎么解析
                    m_VertexArray,
                    location,        // Attribute 的 location
                    componentCount,  // 一个 Attribute 有几个分量
                    type,            // 每个分量的数据类型
                    GL_FALSE,        // 整数类型是否归一化到 [0,1] 或 [-1,1]
                    attribute.Offset // 这个 Attribute 在一个 Vertex 中的字节偏移
                )
            );

            LM_GL_CALL(
                glVertexArrayAttribBinding( // 把一个 Vertex Attribute 连接到某一个 Vertex Buffer Binding Slot
                    m_VertexArray,
                    location,       // Vertex Attribute 的索引，也就是 Shader 中的 location
                    0               // 这个 Attribute 使用哪个 Vertex Buffer Binding Slot
                )
            );
        }
    }

}