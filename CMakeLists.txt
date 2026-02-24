cmake_minimum_required(VERSION 3.20)
project(table_printer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(table_printer INTERFACE)
add_library(table_printer::table_printer ALIAS table_printer)

target_include_directories(table_printer INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

if (MSVC)
  target_compile_options(table_printer INTERFACE /W4 /permissive-)
else()
  target_compile_options(table_printer INTERFACE -Wall -Wextra -Wpedantic)
endif()

include(CTest)
enable_testing()

add_executable(table_printer_basic_test tests/test_basic.cpp)
target_link_libraries(table_printer_basic_test PRIVATE table_printer::table_printer)
add_test(NAME table_printer.basic COMMAND table_printer_basic_test)
