cmake_minimum_required(VERSION 3.16)
project(RayTracing LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(RayTracing
    main.cpp
    Renderer.cpp
    Renderer.hpp
    Scene.cpp
    Scene.hpp
    Object.hpp
    Sphere.hpp
    Triangle.hpp
    Light.hpp
    Vector.hpp
    global.hpp
)

target_compile_features(RayTracing PRIVATE cxx_std_17)

# 编译警告：MSVC 与 GCC/Clang 使用不同选项
if(MSVC)
    target_compile_options(RayTracing PRIVATE /W4)
else()
    target_compile_options(RayTracing PRIVATE
        -Wall
        -Wextra
        -Wshadow
        -Wreturn-type
    )
endif()

# UndefinedBehaviorSanitizer 默认关闭，避免 MinGW 找不到 -lubsan。
# Linux/GCC/Clang 下可按需开启：
#   cmake -S . -B build -DRAYTRACING_ENABLE_UBSAN=ON
option(RAYTRACING_ENABLE_UBSAN "Enable UndefinedBehaviorSanitizer" OFF)

if(RAYTRACING_ENABLE_UBSAN)
    if(MSVC)
        message(FATAL_ERROR "UBSan is not supported by this MSVC configuration")
    endif()

    target_compile_options(RayTracing PRIVATE -fsanitize=undefined)
    target_link_options(RayTracing PRIVATE -fsanitize=undefined)
endif()
