cmake_minimum_required(VERSION 3.18)
project(modsmith CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fPIC -O2 -s -fvisibility=hidden -Wno-write-strings")

add_library(modsmith SHARED
    src/main.cpp
    src/menu.cpp
    src/hook.cpp
    src/logo.cpp
    include/imgui.cpp
    include/imgui_draw.cpp
    include/imgui_tables.cpp
    include/imgui_widgets.cpp
    include/imgui_impl_opengl3.cpp
)

target_include_directories(modsmith PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(modsmith PRIVATE
    log
    android
    EGL
    GLESv3
    dl
)
