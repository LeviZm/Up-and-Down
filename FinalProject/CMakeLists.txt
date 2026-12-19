cmake_minimum_required(VERSION 3.20)
project(UpAndDownGolf)
set(CMAKE_CXX_STANDARD 17)

add_executable(golf main.cpp Database.cpp)
target_include_directories(golf PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(golf PRIVATE ${CMAKE_SOURCE_DIR}/sqlite3.dll)

# Give the program the full path to golf.db so it opens the right file
# no matter which folder it is run from (CLion runs it from cmake-build-debug)
target_compile_definitions(golf PRIVATE GOLF_DB_PATH="${CMAKE_SOURCE_DIR}/golf.db")

# Windows looks for DLLs next to the exe, so copy sqlite3.dll into the build folder after each build
add_custom_command(TARGET golf POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${CMAKE_SOURCE_DIR}/sqlite3.dll $<TARGET_FILE_DIR:golf>)