cmake_minimum_required(VERSION 3.21) # Minimum CMake version required for this project
project(pelota)                      # Project name

set(CMAKE_CXX_STANDARD 17)          # Compile with the C++17 standard
set(CMAKE_CXX_STANDARD_REQUIRED ON) # Fail if the compiler doesn't support C++17, instead of using an older one

find_package(glfw3 CONFIG REQUIRED) # Find GLFW (installed by vcpkg); REQUIRED = stop if it's not found
find_package(OpenGL REQUIRED)       # Find OpenGL, which comes with the system

add_executable(pelota main.cpp)                       # Create the "pelota" executable from main.cpp
target_link_libraries(pelota PRIVATE glfw OpenGL::GL) # Link the executable with GLFW and OpenGL
