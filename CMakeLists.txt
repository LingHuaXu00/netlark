cmake_minimum_required(VERSION 3.20)
project(netlark VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(NETLARK_BUILD_TESTS "Build the netlark test suite" ON)

add_library(netlark
  src/io/Buffer.cpp
  src/io/InetAddress.cpp
  src/io/Socket.cpp
  src/io/SocketOps.cpp
)
add_library(netlark::netlark ALIAS netlark)

target_include_directories(netlark
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_compile_features(netlark PUBLIC cxx_std_17)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(netlark PRIVATE -Wall -Wextra -Wpedantic)
endif()

include(CTest)
if(NETLARK_BUILD_TESTS AND BUILD_TESTING)
  add_subdirectory(tests)
endif()
