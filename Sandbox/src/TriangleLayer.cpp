#include "TriangleLayer.h"
#include "Lumina/Core/Utilities/Log/Log.h"
#include "Lumina/Core/Utilities/Assert/Assert.h"
#include "Lumina/Core/Event/EventDispatcher.h"

#include "Lumina/Renderer/RendererContext.h"
#include "Lumina/Renderer/RenderCommand.h"

#include "Lumina/Renderer/RHI/Core/RHIDevice.h"
#include "Lumina/Renderer/RHI/Core/RHIDefinitions.h"
#include "Lumina/Renderer/RHI/Core/RHIEnums.h"

#include "Lumina/Renderer/RHI/Resource/RHIBuffer.h"

#include "Lumina/Renderer/RHI/Pipeline/RHIVertexLayout.h"
#include "Lumina/Renderer/RHI/Pipeline/RHIVertexArray.h"
#include "Lumina/Renderer/RHI/Pipeline/RHIShader.h"
#include "Lumina/Renderer/RHI/Pipeline/RHIPipelineState.h"

#include "Lumina/Renderer/RHI/RenderTarget/RHISwapChain.h"
#include "Lumina/Renderer/RHI/RenderTarget/RHIFrameBuffer.h"
#include "Lumina/Renderer/RHI/RenderTarget/RHIRenderPass.h"

namespace Lumina
{

    struct TriangleVertex
    {
        float Position[2];
    };

    static TriangleVertex s_TriangleVertices[] =
    {
        { {  0.0f,  0.5f } },
        { { -0.5f, -0.5f } },
        { {  0.5f, -0.5f } }
    };

    TriangleLayer::TriangleLayer()
        : Layer("TriangleLayer")
    {
        RHIDevice* device = RendererContext::GetDevice();

        if (!device)
        {
            LM_CORE_ERROR("TriangleLayer: RHI device is not available.");
            return;
        }

        // VertexBuffer
        {
            BufferDesc bufferDesc;
            bufferDesc.Size = sizeof(s_TriangleVertices);
            bufferDesc.Usage = BufferUsage::Vertex;
            bufferDesc.initialData = s_TriangleVertices;

            m_VertexBuffer = device->CreateBuffer(bufferDesc);
            LM_CORE_ASSERT(m_VertexBuffer, "Failed to create Triangle VertexBuffer.");
        }

        // VertexLayout
        {
            VertexLayoutDesc vertexLayoutDesc;
            vertexLayoutDesc.Stride = sizeof(TriangleVertex);
            vertexLayoutDesc.Attributes =
            {
                {
                    0,                                 // Location
                    VertexFormat::Float2,              // Format
                    offsetof(TriangleVertex, Position) // Offset
                }
            };

            m_VertexLayout = device->CreateVertexLayout(vertexLayoutDesc);
            LM_CORE_ASSERT(m_VertexLayout, "Failed to create Triangle VertexLayout.");
        }

        // VertexArray
        {
            m_VertexArray = device->CreateVertexArray();
            LM_CORE_ASSERT(m_VertexArray, "Failed to create Triangle VertexArray.");

            m_VertexArray->SetVertexLayout(m_VertexLayout.get());
            m_VertexArray->SetVertexBuffer(m_VertexBuffer.get());
        }

        // Shader
        {
            /* Vertex Shader */
            ShaderDesc vertexShaderDesc;
            vertexShaderDesc.Stage = ShaderStage::Vertex;
            vertexShaderDesc.Source = R"(
            #version 330 core

            layout(location = 0) in vec2 a_Position;

            void main()
            {
                gl_Position = vec4(a_Position, 0.0, 1.0);
            }
            )";

            m_VertexShader = device->CreateShader(vertexShaderDesc);
            LM_CORE_ASSERT(m_VertexShader, "Failed to create Triangle Vertex Shader.");

            /* Fragment Shader */
            ShaderDesc fragmentShaderDesc;
            fragmentShaderDesc.Stage = ShaderStage::Fragment;
            fragmentShaderDesc.Source = R"(
            #version 330 core

            out vec4 FragColor;

            void main()
            {
                FragColor = vec4(1.0, 0.2, 0.3, 1.0);
            }
            )";

            m_FragmentShader = device->CreateShader(fragmentShaderDesc);
            LM_CORE_ASSERT(m_FragmentShader, "Failed to create Triangle Fragment Shader.");
        }

        // ShaderProgram
        {
            ShaderProgramDesc shaderProgramDesc;
            shaderProgramDesc.VertexShader = m_VertexShader.get();
            shaderProgramDesc.FragmentShader = m_FragmentShader.get();

            m_ShaderProgram = device->CreateShaderProgram(shaderProgramDesc);
            LM_CORE_ASSERT(m_ShaderProgram, "Failed to create Triangle Shader Program.");
        }

        // PipelineState
        {
            PipelineStateDesc desc;
            desc.ShaderProgram = m_ShaderProgram.get();
            desc.Topology = PrimitiveTopology::Triangles;

            m_PipelineState = device->CreatePipelineState(desc);
            LM_CORE_ASSERT(m_PipelineState, "Failed to create Triangle PipelineState.");
        }

        // RenderPass
        {
            RenderPassDesc desc;
            desc.ColorAttachment.LoadOp = AttachmentLoadOp::Clear;
            desc.ColorAttachment.StoreOp = AttachmentStoreOp::Store;
            desc.ColorAttachment.ClearColorValue[0] = 0.05f;
            desc.ColorAttachment.ClearColorValue[1] = 0.05f;
            desc.ColorAttachment.ClearColorValue[2] = 0.05f;
            desc.ColorAttachment.ClearColorValue[3] = 1.0f;

            desc.DepthAttachment.LoadOp = AttachmentLoadOp::Clear;
            desc.DepthAttachment.StoreOp = AttachmentStoreOp::Store;
            desc.DepthAttachment.ClearDepthValue = 1.0f;

            m_RenderPass = device->CreateRenderPass(desc);
            LM_CORE_ASSERT(m_RenderPass, "Failed to create Triangle RenderPass.");
        }
    }

    void TriangleLayer::OnUpdate(float dt)
    {
        RenderPassBeginInfo beginInfo;
        beginInfo.RenderPass = m_RenderPass.get();
        beginInfo.Target = RendererContext::GetSwapChain()->GetBackBuffer();

        RenderCommand::BeginRenderPass(beginInfo);

        RenderCommand::BindPipeline(m_PipelineState.get());
        RenderCommand::BindVertexArray(m_VertexArray.get());

        RenderCommand::Draw(3);

        RenderCommand::EndRenderPass();
    }

    void TriangleLayer::OnEvent(Event& event)
    {
    }

}
