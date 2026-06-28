cmake_minimum_required(VERSION 3.20)

project(TracerLifecycleObserver LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(tracer_lifecycle
    src/main.cpp
        lib/unique_ptr.h
        lib/shared_ptr.h
)

target_include_directories(tracer_lifecycle PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/lib
)