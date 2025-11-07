cmake_minimum_required(VERSION 3.20)
project(ACG)

set(CMAKE_CXX_STANDARD 17)

# --- Find necessary packages ---
# DO NOT find_package(OpenGL) when using GLAD
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)



# --- Add your executable ---
add_executable(ACG
        main.cpp
        src/Shader/shader.h
        src/Shader/shader.cpp
        src/glad.c
        src/Camera/camera.hpp
        src/Camera/camera.cpp
        src/Globals/globals.cpp
)

# --- Include Directories ---



# Tell CMake where to find the glad/ and KHR/ headers
target_include_directories(ACG PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# --- Link Libraries ---
target_link_libraries(ACG PRIVATE
        glfw     # glfw target
        glm::glm # glm target
        # DO NOT link OpenGL::GL or src/glad.c here
)



# --- Add macOS specific linking ---
# This is what links the actual OpenGL library on your system
if (APPLE)
    target_link_libraries(ACG PRIVATE
            "-framework OpenGL"
            "-framework Cocoa"
            "-framework IOKit"
    )
    # Optional: silence the deprecation warnings for OpenGL on macOS
    target_compile_definitions(ACG PRIVATE GL_SILENCE_DEPRECATION)
endif (APPLE)