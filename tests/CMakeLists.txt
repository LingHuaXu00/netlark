include(FetchContent)

set(CATCH_BUILD_TESTING OFF CACHE BOOL "" FORCE)
set(CATCH_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(CATCH_INSTALL_DOCS OFF CACHE BOOL "" FORCE)
set(CATCH_INSTALL_EXTRAS OFF CACHE BOOL "" FORCE)
set(CATCH_ENABLE_WERROR OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG v3.7.1
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(Catch2)

list(APPEND CMAKE_MODULE_PATH "${catch2_SOURCE_DIR}/extras")
include(Catch)

function(netlark_add_test target)
  add_executable(${target} ${ARGN})
  target_link_libraries(${target} PRIVATE netlark Catch2::Catch2WithMain)
  catch_discover_tests(${target})
endfunction()

netlark_add_test(netlark_test_buffer io/test_buffer.cpp)
netlark_add_test(netlark_test_copy_semantics base/test_copy_semantics.cpp)
netlark_add_test(netlark_test_inet_address io/test_inet_address.cpp)
netlark_add_test(netlark_test_socket io/test_socket.cpp)
