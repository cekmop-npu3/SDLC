cmake_minimum_required(VERSION 3.20)

project(PomodoroAnalytics LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(pomodoro_core
    src/domain.cpp
    src/task_service.cpp
    src/session_journal.cpp
    src/timer_controller.cpp
    src/csv_exporter.cpp
    src/json_repository.cpp
)

target_include_directories(pomodoro_core PUBLIC include)

add_executable(pomodoro_cli src/main.cpp)
target_link_libraries(pomodoro_cli PRIVATE pomodoro_core)

include(CTest)
if(BUILD_TESTING)
    add_executable(pomodoro_tests tests/pomodoro_tests.cpp)
    target_link_libraries(pomodoro_tests PRIVATE pomodoro_core)
    add_test(NAME pomodoro_tests COMMAND pomodoro_tests)
endif()
