cmake_minimum_required(VERSION 3.10)
project(CCTVViewer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(cctv_viewer main.cpp)

# For threading support
find_package(Threads REQUIRED)
target_link_libraries(cctv_viewer Threads::Threads)
