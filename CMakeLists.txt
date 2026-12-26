cmake_minimum_required(VERSION 3.30)
project(Wallpaper)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)

FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.0
)
set(USE_TLS OFF CACHE BOOL "" FORCE)
set(USE_ZLIB OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
        ixwebsocket
        GIT_REPOSITORY https://github.com/machinezone/IXWebSocket.git
        GIT_TAG v11.4.5
)

FetchContent_MakeAvailable(SFML ixwebsocket)
add_executable(Wallpaper main.cpp)
target_link_libraries(Wallpaper SFML::Graphics shell32 ixwebsocket)
target_compile_definitions(Wallpaper PRIVATE UNICODE _UNICODE)
