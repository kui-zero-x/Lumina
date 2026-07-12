add_executable(Sandbox)

target_sources(Sandbox
PRIVATE
    
 "Source/SandboxApp.cpp" "Source/SandboxLayer.h" )

target_link_libraries(Sandbox
    PRIVATE
        Engine
)