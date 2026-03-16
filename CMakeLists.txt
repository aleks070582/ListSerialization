cmake_minimum_required(VERSION 3.20.0)
#include(${CMAKE_SOURCE_DIR}/build/conan_toolchain.cmake)
project(List_serialisation)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
find_package(Catch2 REQUIRED)
find_package(Boost REQUIRED COMPONENTS program_options)
add_library(my_lib
src/utility.cpp
src/utility.h)
target_include_directories( my_lib PUBLIC
${CMAKE_SOURCE_DIR}/src

)
target_link_libraries(my_lib PUBLIC
Boost::program_options)
add_executable(serialisation
src/main.cpp
)
target_link_libraries(serialisation PUBLIC
Boost::program_options
my_lib)
add_executable(test_runner
test/test_runner.cpp
test/ListGenerator.cpp
test/ListGenerator.h)
target_include_directories(test_runner PUBLIC
${CMAKE_SOURCE_DIR}/src)
target_link_libraries(test_runner PUBLIC
Catch2::Catch2WithMain
Boost::program_options
my_lib)
add_test(NAME my_test COMMAND test_runner)


