#include "Lumina/Renderer/Backend/OpenGL/Core/OpenGLDevice.h"
#include "Lumina/Renderer/Backend/OpenGL/Core/OpenGLCommon.h"

#include "Lumina/Renderer/Backend/OpenGL/Resource/OpenGLBuffer.h"
#include "Lumina/Renderer/Backend/OpenGL/Resource/OpenGLTexture.h"
#include "Lumina/Renderer/Backend/OpenGL/Resource/OpenGLSampler.h"
#include "Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLShader.h"
#include "Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLShaderProgram.h"
#include "Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLDescriptor.h"
#include "Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLDescriptorLayout.h"
#include "Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLPipelineState.h"
#include "Lumina/Renderer/Backend/OpenGL/Command/OpenGLCommandBuffer.h"
#include "Lumina/Renderer/Backend/OpenGL/Command/OpenGLCommandQueue.h"
#include "Lumina/Renderer/Backend/OpenGL/RenderTarget/OpenGLFrameBuffer.h"
#include "Lumina/Renderer/Backend/OpenGL/RenderTarget/OpenGLRenderPass.h"
#include "Lumina/Renderer/Backend/OpenGL/RenderTarget/OpenGLSwapChain.h"
#include "Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLVertexArray.h"
#include "Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLVertexLayout.h"


namespace Lumina
{

	OpenGLDevice::OpenGLDevice()
	{
		m_CommandQueue = std::make_unique<OpenGLCommandQueue>();
	}

	OpenGLDevice::~OpenGLDevice()
	{
	}

	void OpenGLDevice::WaitIdle()
	{
		glFinish();
	}

	std::shared_ptr<RHIBuffer> OpenGLDevice::CreateBuffer(const BufferDesc& desc)
	{
		return std::make_shared<OpenGLBuffer>(desc);
	}

	std::shared_ptr<RHIVertexArray> OpenGLDevice::CreateVertexArray()
	{
		return std::make_shared<OpenGLVertexArray>();
	}

	std::shared_ptr<RHIVertexLayout> OpenGLDevice::CreateVertexLayout(const VertexLayoutDesc& desc)
	{
		return std::make_shared<OpenGLVertexLayout>(desc);
	}

	std::shared_ptr<RHITexture> OpenGLDevice::CreateTexture(const TextureDesc& desc)
	{
		return std::make_shared<OpenGLTexture>(desc);
	}

	std::shared_ptr<RHISampler> OpenGLDevice::CreateSampler(const SamplerDesc& desc)
	{
		return std::make_shared<OpenGLSampler>(desc);
	}

	std::shared_ptr<RHIShader> OpenGLDevice::CreateShader(const ShaderDesc& desc)
	{
		return std::make_shared<OpenGLShader>(desc);
	}

	std::shared_ptr<RHIShaderProgram> OpenGLDevice::CreateShaderProgram(const ShaderProgramDesc& desc)
	{
		return std::make_shared<OpenGLShaderProgram>(desc);
	}

	std::shared_ptr<RHIDescriptorLayout> OpenGLDevice::CreateDescriptorLayout(const DescriptorLayoutDesc& desc)
	{
		return std::make_shared<OpenGLDescriptorLayout>(desc);
	}

	std::shared_ptr<RHIDescriptor> OpenGLDevice::CreateDescriptor(const std::shared_ptr<RHIDescriptorLayout>& layout)
	{
		return std::make_shared<OpenGLDescriptor>(layout);
	}

	std::shared_ptr<RHIPipelineState> OpenGLDevice::CreatePipelineState(const PipelineStateDesc& desc)
	{
		return std::make_shared<OpenGLPipelineState>(desc);
	}

	std::shared_ptr<RHIRenderPass> OpenGLDevice::CreateRenderPass(const RenderPassDesc& desc)
	{
		return std::make_shared<OpenGLRenderPass>(desc);
	}

	std::shared_ptr<RHIFrameBuffer> OpenGLDevice::CreateFrameBuffer(const FrameBufferDesc& desc)
	{
		return std::make_shared<OpenGLFrameBuffer>(desc);
	}

	std::shared_ptr<RHICommandBuffer> OpenGLDevice::CreateCommandBuffer()
	{
		return std::make_shared<OpenGLCommandBuffer>();
	}

	RHICommandQueue* OpenGLDevice::GetCommandQueue()
	{
		return m_CommandQueue.get();
	}

}