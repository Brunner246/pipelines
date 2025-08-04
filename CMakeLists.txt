cmake_minimum_required(VERSION 3.31)
project(pipelines)

set(CMAKE_CXX_STANDARD 20)

if(MSVC)
    add_compile_options(/W4 /wd4251 /wd4275)
endif ()

option(BUILD_SHARED_LIBS "Build shared libraries" ON)
option(BUILD_TESTS "Build test programs" ON)

add_subdirectory(src/app)


if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()