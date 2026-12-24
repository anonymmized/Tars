cmake_minimum_required(VERSION 3.20)
project(TARS_tests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
find_package(Catch2 3 REQUIRED)

add_executable(changes_test
    tests/change_detection/changes_test.cpp
    change_detection/changes.cpp
)
target_link_libraries(changes_test PRIVATE Catch2::Catch2WithMain)
enable_testing()
add_test(NAME changes_test COMMAND changes_test)
