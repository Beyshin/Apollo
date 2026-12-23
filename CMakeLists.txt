cmake_minimum_required(VERSION 3.30)
project(Apollo)

set(CMAKE_CXX_STANDARD 23)


include(FetchContent)
FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG 3.4
)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glfw)

FetchContent_Declare(
        glm
        GIT_REPOSITORY https://github.com/g-truc/glm.git
        GIT_TAG        1.0.1
)
FetchContent_MakeAvailable(glm)

find_package(OpenGL REQUIRED)

add_library(glad STATIC external/glad/src/glad.c)
target_include_directories(glad PUBLIC external/glad/include)

add_library(stb INTERFACE)
target_include_directories(stb SYSTEM INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/external/stb
)

add_executable(Apollo
        src/main.cpp
        src/VBO.cpp
        src/VAO.cpp
        src/EBO.cpp
        src/Mesh.cpp
        src/MeshFactory.cpp
        src/Transform.h
        src/Shader.cpp
        src/Shader.h
        src/Camera.cpp
        src/Camera.h
        src/Texture.cpp
        )
target_include_directories(Apollo PRIVATE include)
target_link_libraries(Apollo PRIVATE glad glfw OpenGL::GL glm::glm stb)
