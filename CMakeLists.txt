cmake_minimum_required(VERSION 3.26)

project(FinalFirst VERSION 1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Source and header files

file(GLOB_RECURSE HEADER_FILES CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/src/*.h"
    "${PROJECT_SOURCE_DIR}/src/*.hpp"
)

file(GLOB_RECURSE SOURCE_FILES CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/src/*.c"
    "${PROJECT_SOURCE_DIR}/src/*.cpp"
)

file(GLOB_RECURSE IMGUI_SOURCES CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/include/imgui/*.cpp"
)

# Visual Studio source groups

source_group(
    TREE "${PROJECT_SOURCE_DIR}/src"
    PREFIX "Source Files"
    FILES ${SOURCE_FILES}
)

source_group(
    TREE "${PROJECT_SOURCE_DIR}/src"
    PREFIX "Header Files"
    FILES ${HEADER_FILES}
)

source_group(
    TREE "${PROJECT_SOURCE_DIR}/include"
    PREFIX "External"
    FILES ${IMGUI_SOURCES}
)

# Executable

add_executable(${PROJECT_NAME}
    ${HEADER_FILES}
    ${SOURCE_FILES}
    ${IMGUI_SOURCES}
)

# External dependencies

list(APPEND CMAKE_MODULE_PATH
    "${PROJECT_SOURCE_DIR}/cmake"
)

find_package(OpenGL REQUIRED)

# GLAD

add_library(glad STATIC
    "${PROJECT_SOURCE_DIR}/include/glad/src/glad.c"
)

target_include_directories(glad PUBLIC
    "${PROJECT_SOURCE_DIR}/include/glad/include"
)

# Include directories

target_include_directories(${PROJECT_NAME} PRIVATE
    "${PROJECT_SOURCE_DIR}/src"
    "${PROJECT_SOURCE_DIR}/include"
    "${PROJECT_SOURCE_DIR}/include/assimp"
    "${PROJECT_SOURCE_DIR}/include/stb"
)

# Assimp configuration

configure_file(
    "${PROJECT_SOURCE_DIR}/include/assimp/config.h.in"
    "${PROJECT_SOURCE_DIR}/include/assimp/config.h"
)

# Libraries

target_link_directories(${PROJECT_NAME} PRIVATE
    "${PROJECT_SOURCE_DIR}/lib"
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    glfw3
    glew32
    OpenGL::GL
    fmod_vc
    glad
    assimp-vc143-mt
)

# Visual Studio configuration

set_property(DIRECTORY PROPERTY
    VS_STARTUP_PROJECT ${PROJECT_NAME}
)

set_target_properties(${PROJECT_NAME} PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY
    "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
)

# Copy DLLs and resources

if(WIN32)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
            "${PROJECT_SOURCE_DIR}/dll"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>"

        COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
            "${PROJECT_SOURCE_DIR}/ressource"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>"

        VERBATIM
    )
endif()

# Compiler options

if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /utf-8)
    target_compile_options(glad PRIVATE /utf-8)
endif()