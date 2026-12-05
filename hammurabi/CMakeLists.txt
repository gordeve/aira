cmake_minimum_required(VERSION 3.16)
project(hammurabi LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) 

add_executable(hammurabi
  src/main.cpp
  src/simulation_engine.cpp
  src/save_manager.cpp
  src/console_ui.cpp
)

target_include_directories(hammurabi PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(MSVC)
  target_compile_options(hammurabi PRIVATE /W4 /permissive-)
else()
  target_compile_options(hammurabi PRIVATE -Wall -Wextra -Wpedantic)
endif()