cmake_minimum_required(VERSION 3.28)
project (HashTable VERSION 1.0.0 LANGUAGES CXX )

#=== CREATING COMPILING DATABASE ===#
set(CMAKE_EXPORT_COMPILE_COMMANDS 1)

set( LIB_NAME "account" )
add_subdirectory(lib) # This will ask this lib to be build
set ( APP_NAME "account_simulation")
add_subdirectory(src)

include(CTest)
set ( TEST_DRIVER "all_tests")
add_subdirectory(tests)    # This will ask the tests to be generated

# -------------------------------
# Running the tests:
# -------------------------------
# cmake -S . -B build
# cmake --build build
# ctest --test-dir build

# More information on: 
# https://cmake.org/cmake/help/book/mastering-cmake/chapter/Testing%20With%20CMake%20and%20CTest.html
