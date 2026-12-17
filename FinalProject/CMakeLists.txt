cmake_minimum_required(VERSION 3.20)
project(UpAndDownGolf)
set(CMAKE_CXX_STANDARD 17)

add_executable(golf main.cpp Database.cpp)
target_include_directories(golf PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(golf PRIVATE ${CMAKE_SOURCE_DIR}/sqlite3.dll)