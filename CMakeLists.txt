cmake_minimum_required(VERSION 3.16)
project(binpricing)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(pricing src/main.cpp)
target_include_directories(pricing PRIVATE include)

set_target_properties(pricing PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin"
)
