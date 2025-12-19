cmake_minimum_required(VERSION 3.28)

project(TicTacToe)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS
    ON
    CACHE INTERNAL "")
if(CMAKE_EXPORT_COMPILE_COMMANDS)
    set(CMAKE_CXX_STANDARD_INCLUDE_DIRECTORIES
      ${CMAKE_CXX_IMPLICIT_INCLUDE_DIRECTORIES})
endif()
find_package(Boost CONFIG REQUIRED)
# find_package(Boost REQUIRED COMPONENTS program_options)

add_executable(tic-tac-toe src/main.cpp)
target_link_libraries(tic-tac-toe PRIVATE Boost::boost)
