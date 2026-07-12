cmake_minimum_required(VERSION 3.20)

project(Lumina)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 输出目录
foreach(CONFIG Debug Release RelWithDebInfo MinSizeRel)

    string(TOUPPER ${CONFIG} CONFIG_UPPER)

    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${CONFIG_UPPER}
        ${CMAKE_SOURCE_DIR}/Bin/${CONFIG})

    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_${CONFIG_UPPER}
        ${CMAKE_SOURCE_DIR}/Bin/${CONFIG})

    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_${CONFIG_UPPER}
        ${CMAKE_SOURCE_DIR}/Bin-Intermediate/${CONFIG})

endforeach()

add_subdirectory(Engine)
add_subdirectory(Sandbox)