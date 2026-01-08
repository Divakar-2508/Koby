cmake_minimum_required(VERSION 4.0)
project(Koby)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(Koby 
    src/server.cpp
    src/request.cpp
    src/util.cpp
    src/response.cpp
    src/json.cpp
)

target_include_directories(Koby PUBLIC include)

target_include_directories(Koby PRIVATE libs/tcp/include)
target_link_libraries(Koby PRIVATE ${CMAKE_SOURCE_DIR}/libs/tcp/libtcp.a)

add_executable(koby_example examples/hello_world.cpp)
target_link_libraries(koby_example PRIVATE Koby)
