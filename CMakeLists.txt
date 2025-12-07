cmake_minimum_required(VERSION 3.10)
project(lab3)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Werror=maybe-uninitialized")

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.15.0
  TLS_VERIFY false
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_library(figures_lib
    src/triangle.cpp
    src/hexagon.cpp
    src/octagon.cpp
)
target_include_directories(figures_lib PUBLIC ${PROJECT_SOURCE_DIR}/include)

add_library(array_lib src/array.cpp)
target_include_directories(array_lib PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(array_lib PUBLIC figures_lib)

add_executable(lab3 src/main.cpp)
target_link_libraries(lab3 array_lib figures_lib)

enable_testing()
add_executable(tests test/tests.cpp)
target_link_libraries(tests array_lib figures_lib gtest_main)

add_test(NAME MyProjectTests COMMAND tests)