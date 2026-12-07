cmake_minimum_required(VERSION 3.20)
project(Lab4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

add_library(lab4_race SHARED src/race.cpp)
set_target_properties(lab4_race PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)
target_link_libraries(lab4_race PRIVATE Threads::Threads)

add_executable(task1_race src/task1.cpp)
target_link_libraries(task1_race PRIVATE lab4_race)

add_executable(task2_training src/task2.cpp)
target_link_libraries(task2_training PRIVATE Threads::Threads)

add_executable(task3_readers_writers src/task3.cpp)
target_link_libraries(task3_readers_writers PRIVATE Threads::Threads)
