cmake_minimum_required(VERSION 3.20)
project(ACG)

set(CMAKE_CXX_STANDARD 17)

# Find necessary packages
find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED) # Modern way to find GLFW
find_package(glm REQUIRED)   # <-- ADD THIS to find the GLM library

# No need for include_directories() or link_directories() when using targets

# Add your executable
add_executable(ACG
        main.cpp
        shader.h
        shader.cpp
)

# Link the libraries using their CMake targets
# This automatically adds include directories and libraries to the target.
target_link_libraries(ACG PRIVATE
        OpenGL::GL
        glfw         # <-- Use the glfw target
        glm::glm     # <-- ADD THIS to link GLM
)