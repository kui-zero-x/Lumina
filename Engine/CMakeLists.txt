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

    # Core/Utilities
    "include/Lumina/Core/Utilities/Assert/Assert.h" 
    "include/Lumina/Core/Utilities/Log/Log.h"                   "src/Core/Utilities/Log/Log.cpp"
    "include/Lumina/Core/Utilities/UUID/UUID.h"                 "src/Core/Utilities/UUID/UUID.cpp" 
    "include/Lumina/Core/Utilities/Time/Time.h"                 "src/Core/Utilities/Time/Time.cpp" 
    "include/Lumina/Core/Utilities/Timer/Timer.h"               "src/Core/Utilities/Timer/Timer.cpp" 
    "include/Lumina/Core/Utilities/FileSystem/FileSystem.h"     "src/Core/Utilities/FileSystem/FileSystem.cpp" 
    "include/Lumina/Core/Utilities/Path/Path.h"                 "src/Core/Utilities/Path/Path.cpp" 
    # Core/Application
    "include/Lumina/Core/Application/EntryPoint.h" 
    "include/Lumina/Core/Application/Application.h"             "src/Core/Application/Application.cpp" 
    # Core/Events
    "include/Lumina/Core/Events/Event.h" 
    "include/Lumina/Core/Events/EventDispatcher.h" 
    "include/Lumina/Core/Events/ApplicationEvent.h" 
    # Core/Layer
    "include/Lumina/Core/Layer/Layer.h"                         "src/Core/Layer/Layer.cpp" 
    "include/Lumina/Core/Layer/LayerStack.h"                    "src/Core/Layer/LayerStack.cpp"

    # Platform/Window
    "include/Lumina/Platform/Window/Window.h"                   "src/Platform/Window/Window.cpp" 
    "include/Lumina/Platform/Window/GLFWWindow.h"               "src/Platform/Window/GLFWWindow.cpp" 
  )

## 设置头文件目录
target_include_directories(Engine  ## Engine 自己需要这个目录，任何链接 Engine 的项目也需要这个目录。
    PUBLIC
	    include  ## 以后就可以直接 #include <Lumina/Core/Base.h>
			 
)

## 配置依赖项
find_package(spdlog CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)

target_link_libraries(Engine
    PUBLIC
        spdlog::spdlog  # 就可以直接使用 include <spdlog/spdlog.h>
        glfw
)