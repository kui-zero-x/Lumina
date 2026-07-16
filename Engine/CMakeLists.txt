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
    # Core/Event
    "include/Lumina/Core/Event/Event.h" 
    "include/Lumina/Core/Event/EventDispatcher.h" 
    "include/Lumina/Core/Event/ApplicationEvent.h" 
    # Core/Layer
    "include/Lumina/Core/Layer/Layer.h"                         "src/Core/Layer/Layer.cpp" 
    "include/Lumina/Core/Layer/LayerStack.h"                    "src/Core/Layer/LayerStack.cpp"
    # Core/Window
    "include/Lumina/Core/Window/Window.h"                       "src/Core/Window/Window.cpp"
    
    # Platform/Windows/GLFW
    "include/Lumina/Platform/Windows/GLFW/GLFWWindow.h"         "src/Platform/Windows/GLFW/GLFWWindow.cpp" 
   "include/Lumina/Core/Event/KeyEvent.h" "include/Lumina/Core/Event/MouseEvent.h" "include/Lumina/Core/Input/KeyCode.h" "include/Lumina/Core/Input/MouseCode.h" "include/Lumina/Core/Input/CursorMode.h" "include/Lumina/Core/Input/Input.h" "src/Core/Input/Input.cpp" "src/Platform/Windows/GLFW/GLFWInput.cpp" "include/Lumina/Core/Window/WindowMode.h")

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