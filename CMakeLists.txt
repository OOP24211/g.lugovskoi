cmake_minimum_required(VERSION 3.29)
project(lab1)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
FetchContent_MakeAvailable(googletest)

add_executable(lab1
        main.cpp
        source/lru_cache.cpp
        source/lfu_cache.cpp
        source/cache_wrapper.cpp
        source/fibonacci_calculator.cpp
)

target_include_directories(lab1 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(test_lab1
        tests/test_cache.cpp
        source/lru_cache.cpp
        source/lfu_cache.cpp
        source/cache_wrapper.cpp
        source/fibonacci_calculator.cpp
)

target_include_directories(test_lab1 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(test_lab1 GTest::gtest_main)

enable_testing()
add_test(NAME CacheTests COMMAND test_lab1)