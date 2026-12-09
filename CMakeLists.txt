cmake_minimum_required(VERSION 3.16...4.4)
project(Queue LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(queue_impl queue.cpp)
target_include_directories(queue_impl PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

add_executable(Queue main.cpp)
target_link_libraries(Queue PRIVATE queue_impl)

include(CTest)
if(BUILD_TESTING)
    find_package(GTest 1.14 QUIET)
    if(NOT GTest_FOUND)
        include(FetchContent)
        set(gtest_force_shared_crt ON CACHE BOOL "Use the shared MSVC runtime")
        FetchContent_Declare(
            googletest
            URL https://codeload.github.com/google/googletest/zip/refs/tags/v1.16.0
        )
        FetchContent_MakeAvailable(googletest)
    endif()

    add_executable(QueueTests queue_test.cpp)
    target_link_libraries(QueueTests PRIVATE queue_impl GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(QueueTests)
endif()
