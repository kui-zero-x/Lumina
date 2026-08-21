add_library(Engine STATIC)

 target_compile_definitions(Engine
    PUBLIC
        $<$<CONFIG:Debug>:LM_CONFIG_DEBUG>
        $<$<CONFIG:Release>:LM_CONFIG_RELEASE>
        $<$<CONFIG:Debug>:LM_ENABLE_ASSERTS>
)

## 添加源码
target_sources(Engine
    PRIVATE
    "include/Lumina/Lumina.h" 

    # Core
    "include/Lumina/Core/Base.h"
    "include/Lumina/Core/BuildConfig.h"
    "include/Lumina/Core/Compiler.h"
    "include/Lumina/Core/Config.h"
    "include/Lumina/Core/Defines.h"
    "include/Lumina/Core/EnumFlags.h" 
    "include/Lumina/Core/Export.h"
    "include/Lumina/Core/Platform.h"
    "include/Lumina/Core/Version.h"
    ## Core/Utilities
    "include/Lumina/Core/Utilities/Assert/Assert.h" 
    "include/Lumina/Core/Utilities/Log/Log.h"                   "src/Core/Utilities/Log/Log.cpp"
    "include/Lumina/Core/Utilities/UUID/UUID.h"                 "src/Core/Utilities/UUID/UUID.cpp" 
    "include/Lumina/Core/Utilities/Time/Time.h"                 "src/Core/Utilities/Time/Time.cpp" 
    "include/Lumina/Core/Utilities/Timer/Timer.h"               "src/Core/Utilities/Timer/Timer.cpp" 
    "include/Lumina/Core/Utilities/FileSystem/FileSystem.h"     "src/Core/Utilities/FileSystem/FileSystem.cpp" 
    "include/Lumina/Core/Utilities/Path/Path.h"                 "src/Core/Utilities/Path/Path.cpp" 
    ## Core/Application
    "include/Lumina/Core/Application/EntryPoint.h" 
    "include/Lumina/Core/Application/Application.h"             "src/Core/Application/Application.cpp" 
    ## Core/Event
    "include/Lumina/Core/Event/Event.h" 
    "include/Lumina/Core/Event/EventDispatcher.h" 
    "include/Lumina/Core/Event/ApplicationEvent.h" 
    "include/Lumina/Core/Event/KeyEvent.h" 
    "include/Lumina/Core/Event/MouseEvent.h" 
    ## Core/Input
    "include/Lumina/Core/Input/KeyCode.h" 
    "include/Lumina/Core/Input/MouseCode.h" 
    "include/Lumina/Core/Input/CursorMode.h" 
    "include/Lumina/Core/Input/Input.h"                         "src/Core/Input/Input.cpp" 
    ## Core/Layer
    "include/Lumina/Core/Layer/Layer.h"                         "src/Core/Layer/Layer.cpp" 
    "include/Lumina/Core/Layer/LayerStack.h"                    "src/Core/Layer/LayerStack.cpp"
    ## Core/Window
    "include/Lumina/Core/Window/Window.h"                       "src/Core/Window/Window.cpp"
    "include/Lumina/Core/Window/WindowMode.h" 
    
    # Platform
    ## Platform/Windows/GLFW
    "include/Lumina/Platform/Windows/GLFW/GLFWWindow.h"         "src/Platform/Windows/GLFW/GLFWWindow.cpp"
    "include/Lumina/Platform/Windows/GLFW/GLFWInput.h"          "src/Platform/Windows/GLFW/GLFWInput.cpp" 

    # Renderer
    "include/Lumina/Renderer/Renderer.h"                        "src/Renderer/Renderer.cpp" 
    "include/Lumina/Renderer/RendererContext.h"                 "src/Renderer/RendererContext.cpp"
    "include/Lumina/Renderer/RenderCommand.h"                   "src/Renderer/RenderCommand.cpp" 
    "include/Lumina/Renderer/RendererFactory.h"                 "src/Renderer/RendererFactory.cpp"
    ## Renderer/RHI/Core
    "include/Lumina/Renderer/RHI/Core/RHI.h" 
    "include/Lumina/Renderer/RHI/Core/RHITypes.h" 
    "include/Lumina/Renderer/RHI/Core/RHIEnums.h" 
    "include/Lumina/Renderer/RHI/Core/RHIDefinitions.h" 
    "include/Lumina/Renderer/RHI/Core/RHIContext.h" 
    "include/Lumina/Renderer/RHI/Core/RHIDevice.h" 
    ## Renderer/RHI/Resource
    "include/Lumina/Renderer/RHI/Resource/Resource.h" 
    "include/Lumina/Renderer/RHI/Resource/RHIBuffer.h" 
    "include/Lumina/Renderer/RHI/Resource/RHITexture.h" 
    "include/Lumina/Renderer/RHI/Resource/RHISampler.h" 
    ## Renderer/RHI/Pipeline
    "include/Lumina/Renderer/RHI/Pipeline/RHIVertexLayout.h" 
    "include/Lumina/Renderer/RHI/Pipeline/RHIShader.h" 
    "include/Lumina/Renderer/RHI/Pipeline/RHIShaderProgram.h" 
    "include/Lumina/Renderer/RHI/Pipeline/RHIDescriptor.h" 
    "include/Lumina/Renderer/RHI/Pipeline/RHIDescriptorLayout.h" 
    "include/Lumina/Renderer/RHI/Pipeline/RHIPipelineState.h" 
    "include/Lumina/Renderer/RHI/Pipeline/RHIVertexArray.h" 
    ## Renderer/RHI/RenderTarget
    "include/Lumina/Renderer/RHI/RenderTarget/RHIRenderPass.h" 
    "include/Lumina/Renderer/RHI/RenderTarget/RHIFrameBuffer.h" 
    "include/Lumina/Renderer/RHI/RenderTarget/RHISwapChain.h" 
    ## Renderer/RHI/Command
    "include/Lumina/Renderer/RHI/Command/RHICommandQueue.h" 
    "include/Lumina/Renderer/RHI/Command/RHICommandBuffer.h"
    ## Renderer/Backend/OpenGL
    "include/Lumina/Renderer/Backend/OpenGL/OpenGLFactory.h"                    "src/Renderer/Backend/OpenGL/OpenGLFactory.cpp"
    ## Renderer/Backend/OpenGL/Core
    "include/Lumina/Renderer/Backend/OpenGL/Core/OpenGLContext.h"               "src/Renderer/Backend/OpenGL/Core/OpenGLContext.cpp" 
    "include/Lumina/Renderer/Backend/OpenGL/Core/OpenGLDevice.h"                "src/Renderer/Backend/OpenGL/Core/OpenGLDevice.cpp"
    "include/Lumina/Renderer/Backend/OpenGL/Core/OpenGLCommon.h" 
    "include/Lumina/Renderer/Backend/OpenGL/Core/OpenGLUtils.h"
    ## Renderer/Backend/OpenGL/Resource 
    "include/Lumina/Renderer/Backend/OpenGL/Resource/OpenGLBuffer.h"            "src/Renderer/Backend/OpenGL/Resource/OpenGLBuffer.cpp" 
    "include/Lumina/Renderer/Backend/OpenGL/Resource/OpenGLTexture.h"           "src/Renderer/Backend/OpenGL/Resource/OpenGLTexture.cpp"
    "include/Lumina/Renderer/Backend/OpenGL/Resource/OpenGLSampler.h"           "src/Renderer/Backend/OpenGL/Resource/OpenGLSampler.cpp" 
    ## Renderer/Backend/OpenGL/Pipeline
    "include/Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLVertexLayout.h"      "src/Renderer/Backend/OpenGL/Pipeline/OpenGLVertexLayout.cpp" 
    "include/Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLShader.h"            "src/Renderer/Backend/OpenGL/Pipeline/OpenGLShader.cpp" 
    "include/Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLShaderProgram.h"     "src/Renderer/Backend/OpenGL/Pipeline/OpenGLShaderProgram.cpp" 
    "include/Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLDescriptorLayout.h"  "src/Renderer/Backend/OpenGL/Pipeline/OpenGLDescriptorLayout.cpp" 
    "include/Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLDescriptor.h"        "src/Renderer/Backend/OpenGL/Pipeline/OpenGLDescriptor.cpp" 
    "include/Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLPipelineState.h"     "src/Renderer/Backend/OpenGL/Pipeline/OpenGLPipelineState.cpp" 
    "include/Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLVertexArray.h"       "src/Renderer/Backend/OpenGL/Pipeline/OpenGLVertexArray.cpp"
    ## Renderer/Backend/OpenGL/RenderTarget
    "include/Lumina/Renderer/Backend/OpenGL/RenderTarget/OpenGLFrameBuffer.h"   "src/Renderer/Backend/OpenGL/RenderTarget/OpenGLFrameBuffer.cpp" 
    "include/Lumina/Renderer/Backend/OpenGL/RenderTarget/OpenGLRenderPass.h"    "src/Renderer/Backend/OpenGL/RenderTarget/OpenGLRenderPass.cpp" 
    "include/Lumina/Renderer/Backend/OpenGL/RenderTarget/OpenGLSwapChain.h"     "src/Renderer/Backend/OpenGL/RenderTarget/OpenGLSwapChain.cpp" 
    ## Renderer/Backend/OpenGL/Command
    "include/Lumina/Renderer/Backend/OpenGL/Command/OpenGLCommandBuffer.h"      "src/Renderer/Backend/OpenGL/Command/OpenGLCommandBuffer.cpp" 
    "include/Lumina/Renderer/Backend/OpenGL/Command/OpenGLCommandQueue.h"       "src/Renderer/Backend/OpenGL/Command/OpenGLCommandQueue.cpp"
    ## Renderer/Backend/OpenGL/Debug
    "include/Lumina/Renderer/Backend/OpenGL/Debug/OpenGLError.h"                "src/Renderer/Backend/OpenGL/Debug/OpenGLError.cpp" 
    "include/Lumina/Renderer/Backend/OpenGL/Debug/OpenGLDebug.h"                "src/Renderer/Backend/OpenGL/Debug/OpenGLDebug.cpp" 
    "include/Lumina/Renderer/Backend/OpenGL/Debug/OpenGLDebugMacros.h"

    ## Test
    "Test/Render/TriangleLayer.h" "Test/Render/TriangleLayer.cpp")

## 设置头文件目录
target_include_directories(Engine  ## Engine 自己需要这个目录，任何链接 Engine 的项目也需要这个目录。
    PUBLIC
	    include  ## 以后就可以直接 #include <Lumina/Core/Base.h>
			 
)

## 配置依赖项
find_package(spdlog CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)

target_link_libraries(Engine
    PUBLIC
        spdlog::spdlog  # 就可以直接使用 include <spdlog/spdlog.h>
        glfw
        glad::glad
)