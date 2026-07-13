add_executable(Sandbox)

target_sources(Sandbox
PRIVATE
    
 "src/SandboxApp.cpp" "src/SandboxLayer.h" )

target_link_libraries(Sandbox
    PRIVATE
        Engine
)