cmake_minimum_required(VERSION 3.16)
project(lsm-tree-storage-engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(lsm src/kv_store.cpp)
target_include_directories(lsm PUBLIC include)
target_compile_options(lsm PRIVATE -Wall -Wextra)

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.14.0
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(lsm_tests tests/kv_store_test.cpp)
target_link_libraries(lsm_tests PRIVATE lsm GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(lsm_tests)
