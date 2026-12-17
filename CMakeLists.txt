cmake_minimum_required(VERSION 3.16)
project(hyperloglog_standalone LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

enable_testing()

add_library(hyperloglog
  src/hyperloglog.cpp
  src/hyperloglog_presto.cpp
)
target_include_directories(hyperloglog PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(hyperloglog PUBLIC Threads::Threads)

add_executable(hyperloglog_test test/hyperloglog_test.cpp)
target_link_libraries(hyperloglog_test PRIVATE hyperloglog)

foreach(test_case IN ITEMS strings integers invalid-precision concurrent-insertions presto-scaffold)
  add_test(NAME hyperloglog_${test_case} COMMAND hyperloglog_test ${test_case})
endforeach()

add_custom_target(check
  COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure --parallel
  WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
  USES_TERMINAL
)
add_dependencies(check hyperloglog_test)
