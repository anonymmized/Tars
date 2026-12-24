cmake_minimum_required(VERSION 3.20)
project(TARS_tests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenSSL REQUIRED)
find_package(nlohmann_json REQUIRED)

include(CTest)

# CORE

add_library(tars_core
    application.cpp
    parsecmd.cpp
    start/start.cpp
    start/collectFiles.cpp
    change_detection/changes.cpp
)
add_executable(tars
    main.cpp
)
target_link_libraries(tars_core
    PRIVATE OpenSSL::Crypto
    PUBLIC nlohmann_json::nlohmann_json
)
target_link_libraries(tars PRIVATE tars_core)

# TESTS

if (BUILD_TESTING) 
    find_package(Catch2 3 REQUIRED)
    add_executable(changes_test tests/change_detection/changes_test.cpp)
    target_link_libraries(changes_test PRIVATE tars_core Catch2::Catch2WithMain)
    add_test(NAME changes_test COMMAND changes_test)
endif()

target_include_directories(tars_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
