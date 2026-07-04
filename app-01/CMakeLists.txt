cmake_minimum_required(VERSION 3.20)

project(ambiente_cpp_oo VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(project_core
    src/Task.cpp
    src/FeatureTask.cpp
    src/BugTask.cpp
    src/Project.cpp
    src/ConsoleReport.cpp
)

target_include_directories(project_core PUBLIC include)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(project_core PRIVATE -Wall -Wextra -Wpedantic -Wconversion)
endif()

add_executable(project_app src/main.cpp)
target_link_libraries(project_app PRIVATE project_core)

enable_testing()
add_executable(project_tests tests/ProjectTests.cpp)
target_link_libraries(project_tests PRIVATE project_core)
add_test(NAME project_tests COMMAND project_tests)

