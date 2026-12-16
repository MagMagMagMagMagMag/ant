cmake_minimum_required(VERSION 4.2)

project(ant)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(wxWidgets REQUIRED COMPONENTS core base)

add_executable(ant main.cc ant.cc)

target_link_libraries(ant PRIVATE wxWidgets::wxWidgets)
add_executable(antlab EXCLUDE_FROM_ALL main.cc ant.cc)
target_link_libraries(antlab PRIVATE wxWidgets::wxWidgets)
