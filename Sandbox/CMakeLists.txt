add_executable(Sandbox)

target_sources(Sandbox
PRIVATE
    
 "src/SandboxApp.cpp" 
 "src/SandboxLayer.h"
 "src/TriangleLayer.h" "src/TriangleLayer.cpp" )

target_link_libraries(Sandbox
    PRIVATE
        Engine
)
