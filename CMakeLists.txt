cmake_minimum_required(VERSION 4.4)
project(mediaplayer_native)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

find_package(JNI REQUIRED)
find_package(cppwinrt CONFIG REQUIRED)

add_library(mediaplayer_native SHARED
        utility.cpp
        mediaplayer.cpp
        mediasession.cpp
)

target_include_directories(mediaplayer_native PRIVATE ${JNI_INCLUDE_DIRS})
target_link_libraries(mediaplayer_native PRIVATE ${JNI_LIBRARIES}
        Microsoft::CppWinRT
        WindowsApp.lib
)