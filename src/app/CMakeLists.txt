cmake_minimum_required(VERSION 3.31)
project(app)

set(CMAKE_CXX_STANDARD 20)

set(SOURCES
    main.cpp
)

add_executable(${PROJECT_NAME}
)

target_sources(${PROJECT_NAME}
    PRIVATE
    ${SOURCES}
)
