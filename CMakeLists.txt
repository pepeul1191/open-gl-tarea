cmake_minimum_required(VERSION 3.10)
project(hw2_glfw)

message("Source of application: ${CMAKE_SOURCE_DIR}")
message("Subproject name: ${PROJECT_NAME}")

# Configurar directorios de salida
set(CMAKE_BINARY_DIR "${CMAKE_SOURCE_DIR}/bin")
set(EXECUTABLE_OUTPUT_PATH ${CMAKE_BINARY_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# Enable C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)
set(CMAKE_BUILD_TYPE Release)

# Encontrar OpenGL
find_package(OpenGL REQUIRED)

# Directorios de include
include_directories(
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/lib/glad/include
    ${CMAKE_SOURCE_DIR}/freeimage
)

# Archivos fuente - AGREGAR TextureLoader.cpp
set(SOURCES
    hw2_glfw.cpp
    shaders.cpp
    Sphere.cpp
    TextureLoader.cpp           # ← AGREGADO
    ${CMAKE_SOURCE_DIR}/lib/glad/src/glad.c
)

# Archivos de cabecera
set(HEADERS
    shaders.h
    Sphere.h
    TextureLoader.h             # ← AGREGADO
    geometry3.h
)

# Crear ejecutable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Enlazar bibliotecas

target_link_libraries(${PROJECT_NAME}
    ${OPENGL_gl_LIBRARY}
    glfw
    freeimage
    SOIL                # ← AGREGAR
    ${CMAKE_DL_LIBS}
)

# Mensajes de depuración
message("Build mode: ${CMAKE_BUILD_TYPE}")
message("C++ standard: ${CMAKE_CXX_STANDARD}")
message("Executable will be in: ${EXECUTABLE_OUTPUT_PATH}")