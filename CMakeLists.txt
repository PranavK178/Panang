cmake_minimum_required(VERSION 3.16)
project(panang CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_executable(panang
    src/main.cpp
    src/lexer.cpp
    src/parser.cpp
    src/interpreter.cpp
    src/environment.cpp
    src/value.cpp
    src/native.cpp
)

enable_testing()
add_test(NAME golden_suite COMMAND bash ${CMAKE_SOURCE_DIR}/tests/run_tests.sh
          WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
