cmake_minimum_required(VERSION 3.21) # Versión mínima de CMake necesaria para este proyecto
project(pelota)                      # Nombre del proyecto

set(CMAKE_CXX_STANDARD 17)          # Compila usando el estándar C++17
set(CMAKE_CXX_STANDARD_REQUIRED ON) # Da error si el compilador no soporta C++17, en vez de usar uno anterior

find_package(glfw3 CONFIG REQUIRED) # Busca GLFW (lo instala vcpkg); REQUIRED = se detiene si no lo encuentra
find_package(OpenGL REQUIRED)       # Busca OpenGL, que viene con el sistema

add_executable(pelota main.cpp)                       # Crea el ejecutable "pelota" a partir de main.cpp
target_link_libraries(pelota PRIVATE glfw OpenGL::GL) # Enlaza el ejecutable con GLFW y OpenGL
