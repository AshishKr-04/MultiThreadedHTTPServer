cmake_minimum_required(VERSION 3.20)
project(MultiThreadedHTTPServer)

set(CMAKE_CXX_STANDARD 17)

add_executable(
    MultiThreadedHTTPServer
    src/main.cpp
    src/server.cpp
    src/http_parser.cpp
    src/response.cpp
    src/thread_pool.cpp
)

target_link_libraries(
    MultiThreadedHTTPServer
    ws2_32
)
