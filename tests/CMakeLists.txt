project(Tests)

include(GoogleTest)

find_package(GTest CONFIG REQUIRED)

set(SOURCE_FILES
        test_pipelines.cc
)
add_executable(${PROJECT_NAME}
        ${SOURCE_FILES}
)

target_link_libraries(${PROJECT_NAME} PRIVATE
        GTest::gtest
        GTest::gtest_main
)

add_test(NAME Tests COMMAND ${PROJECT_NAME})
