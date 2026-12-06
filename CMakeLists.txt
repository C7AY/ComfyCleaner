cmake_minimum_required(VERSION 3.20)
project(ComfyCleanerGUI LANGUAGES CXX RC)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Single standalone executable: link C/C++ runtime statically
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

add_executable(ComfyCleanerGUI WIN32
    src/main.cpp
    src/resource.rc
)

target_compile_definitions(ComfyCleanerGUI PRIVATE
    NOMINMAX
    WIN32_LEAN_AND_MEAN
    UNICODE
    _UNICODE
)

if(MSVC)
    target_compile_options(ComfyCleanerGUI PRIVATE /W4 /utf-8)
else()
    target_compile_options(ComfyCleanerGUI PRIVATE -Wall -Wextra)
    target_link_options(ComfyCleanerGUI PRIVATE -static -static-libgcc -static-libstdc++ -municode)
endif()

target_link_libraries(ComfyCleanerGUI PRIVATE
    Advapi32
    Comctl32
    Shell32
    Ole32
    User32
    Gdi32
    Gdiplus
    Dwmapi
    Winhttp
    Uxtheme
)
