cmake_minimum_required(VERSION 3.20)

project(task_manager_qt VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(task_manager
    src/main.cpp
    src/MainWindow.cpp
    src/TaskDialog.cpp
    src/TaskRepository.cpp
    src/Task.cpp
)

target_include_directories(task_manager PRIVATE include)
target_link_libraries(task_manager PRIVATE Qt6::Widgets)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(task_manager PRIVATE -Wall -Wextra -Wpedantic -Wconversion)
endif()

set_target_properties(task_manager PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)

enable_testing()

qt_add_executable(task_repository_tests
    tests/TaskRepositoryTests.cpp
    src/TaskRepository.cpp
    src/Task.cpp
)

target_include_directories(task_repository_tests PRIVATE include)
target_link_libraries(task_repository_tests PRIVATE Qt6::Core)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(task_repository_tests PRIVATE -Wall -Wextra -Wpedantic -Wconversion)
endif()

add_test(NAME task_repository_tests COMMAND task_repository_tests)
