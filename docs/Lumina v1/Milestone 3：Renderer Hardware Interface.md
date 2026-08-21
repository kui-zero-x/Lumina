# 一、实际完成部分（优化后的版本）

### Core

- ☑️ RHI Base
	- RHI
	- RHITypes
	- RHIEnums
	- RHIDefinitions
	- RHIFactory
- ☑️ RHIContext
* ✅ RHIDevice

### Resource

* ✅ RHIBuffer
* ✅ RHITexture
* ✅ RHISampler

### Pipeline

- ✅ RHIVertexLayout
* ✅ RHIShader
* ☑️ RHIShaderProgram
* ✅ RHIDescriptor
	* ✅ RHIDescriptorLayout
* ✅ RHIPipelineState

### Render Target

* ✅ RHIRenderPass
* ✅ RHIFrameBuffer
* ✅ RHISwapChain

### Command

* ✅ RHICommandQueue
* ✅ RHICommandBuffer

### OpenGL Backend

- ☑️ OpenGLContext
- ☑️ OpenGLDevice
- ☑️ OpenGLCommandQueue
- ☑️ OpenGLCommandBuffer
- ☑️ OpenGLBuffer
- ☑️ OpenGLVertexLayout
- ☑️ OpenGLShader
- ☑️ OpenGLDescriptor
- ☑️ OpenGLShaderProgram
- ☑️ OpenGLPipelineState
- ☑️ OpenGLTexture
- ☑️ OpenGLSampler
- ☑️ OpenGLFrameBuffer
- ☑️ OpenGLRenderPass
- ☑️ OpenGLSwapChain

> [!important]
> *注意：OpenGL Backend 统一使用 OpenGL 4.5 Core Profile + Direct State Access（DSA）API，不使用已被 DSA 替代的 Bind-to-edit 接口。*

### Renderer Layer

- ☑️ Renderer
	- ☑️ RendererAPI
	- ☑️ RendererContext
	- ☑️ Renderer
	- ☑️ RenderCommand

### ☑️⚡ OpenGL Debug Layer

### ☑️ Renderer 接入 Application

### ☑️⚡ 引入 `RHIVertexArray` 管理 VBO、IBO、VBLayout

### ☑️ 渲染 TriangleLayer

