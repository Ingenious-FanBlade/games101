cmake_minimum_required(VERSION 3.16)
project(BezierCurve LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# OpenCV_DIR 优先使用命令行/缓存中传入的值。
# 未传入时，按本机常见安装位置给一个默认值。
if(NOT DEFINED OpenCV_DIR)
    if(WIN32)
        if(MINGW)
            set(OpenCV_DIR "D:/opencv/build/x64/mingw" CACHE PATH "OpenCV build directory")
        elseif(MSVC)
            set(OpenCV_DIR "D:/opencv/build" CACHE PATH "OpenCV build directory")
        endif()
    endif()
endif()

find_package(OpenCV REQUIRED)

add_executable(BezierCurve main.cpp)

target_include_directories(BezierCurve PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(BezierCurve PRIVATE ${OpenCV_LIBS})

# Windows 下把 OpenCV 运行库复制到 exe 所在目录，避免运行时找不到 DLL。
if(WIN32)
    file(GLOB _opencv_dlls "${OpenCV_INSTALL_PATH}/bin/*.dll")
    if(_opencv_dlls)
        add_custom_command(TARGET BezierCurve POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    ${_opencv_dlls}
                    "$<TARGET_FILE_DIR:BezierCurve>")
    endif()
endif()
