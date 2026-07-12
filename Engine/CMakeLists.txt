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
        Source/Lumina/Core/Utilities/Log/Log.cpp
  "Include/Lumina/Core/Utilities/Assert/Assert.h" "Include/Lumina/Core/Utilities/UUID/UUID.h" "Source/Lumina/Core/Utilities/UUID/UUID.cpp" "Include/Lumina/Core/Utilities/Time/Time.h" "Source/Lumina/Core/Utilities/Time/Time.cpp" "Include/Lumina/Core/Utilities/Timer/Timer.h" "Source/Lumina/Core/Utilities/Timer/Timer.cpp" "Include/Lumina/Core/Utilities/FileSystem/FileSystem.h" "Source/Lumina/Core/Utilities/FileSystem/FileSystem.cpp" "Include/Lumina/Core/Utilities/Path/Path.h" "Source/Lumina/Core/Utilities/Path/Path.cpp" "Include/Lumina/Runtime/Application/Application.h" "Source/Lumina/Runtime/Application/Application.cpp" "Include/Lumina/Lumina.h"  "Include/Lumina/Runtime/Application/EntryPoint.h" "Include/Lumina/Runtime/Window/Window.h" "Include/Lumina/Runtime/Window/GLFWWindow.h" "Source/Lumina/Runtime/Window/Window.cpp" "Source/Lumina/Runtime/Window/GLFWWindow.cpp" "Include/Lumina/Runtime/Event/EventType.h" "Include/Lumina/Runtime/Event/EventCategory.h" "Include/Lumina/Runtime/Event/Event.h" "Include/Lumina/Runtime/Event/EventDispatcher.h" "Include/Lumina/Runtime/Event/ApplicationEvent.h" "Include/Lumina/Runtime/Layer/Layer.h" "Source/Lumina/Runtime/Layer/Layer.cpp" "Include/Lumina/Runtime/Layer/LayerStack.h" "Source/Lumina/Runtime/Layer/LayerStack.cpp")

## 设置头文件目录
target_include_directories(Engine  ## Engine 自己需要这个目录，任何链接 Engine 的项目也需要这个目录。
    PUBLIC
	    Include/Lumina  ## 以后就可以直接 #include <Core/Base.h>
			 
)

## 配置依赖项
find_package(spdlog CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)

target_link_libraries(Engine
    PUBLIC
        spdlog::spdlog  # 就可以直接使用 include <spdlog/spdlog.h>
        glfw
)