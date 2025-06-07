cmake_minimum_required(VERSION 3.15.0)
project(fast_corner_detector_client)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

find_package(OpenCV)
include_directories(${OpenCV_INCLUDE_DIRS})
include_directories(include)

file(GLOB SOURCES "src/*.cpp")

add_executable(fast_corner_detector_client ${SOURCES})

target_link_libraries(fast_corner_detector_client ${OpenCV_LIBS} pthread) 