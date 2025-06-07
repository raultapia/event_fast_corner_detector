cmake_minimum_required(VERSION 3.15.0)
project(corner_detector)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

find_package(OpenCV)
find_package(OpenEV)
find_package(Threads REQUIRED)

include_directories(${OpenCV_INCLUDE_DIRS})
include_directories(/home/petalinux/openev/include)
include_directories(include)

file(GLOB SOURCES "src/*.cpp")

add_executable(corner_detector ${SOURCES})

target_link_libraries(corner_detector openev ${OpenCV_LIBS} ${CMAKE_THREAD_LIBS_INIT})