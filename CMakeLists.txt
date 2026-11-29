cmake_minimum_required(VERSION 3.16)
project(program LANGUAGES C CXX)

# Runtime MSVC estático
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    add_compile_options(/std:c++latest)
endif()

# Standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Sources da lib
file(GLOB_RECURSE SOURCE_SRC src/*.cpp)

# Executável
add_executable(program
    ${SOURCE_SRC}
)

# Includes
target_include_directories(program PRIVATE
    include
    
)

# MSVC warnings e Configurações de Otimização Multiplataforma
if(MSVC)
    target_compile_options(program PRIVATE
        /permissive-
        /W3
        /bigobj
        $<$<CONFIG:Release>:/O2>
        $<$<CONFIG:Release>:/Oi>
        $<$<CONFIG:Release>:/Ot>
        $<$<CONFIG:Release>:/Oy>
        $<$<CONFIG:Release>:/arch:AVX2>
        $<$<CONFIG:Release>:/fp:fast>
    )
else()
    target_compile_options(program PRIVATE
        -Werror
        -Wall
        -Wextra
        $<$<CONFIG:Release>:-O3>
        $<$<CONFIG:Release>:-ffast-math>
        $<$<CONFIG:Release>:-march=native>
    )
endif()
