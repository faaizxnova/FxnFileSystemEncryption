cmake_minimum_required(VERSION 3.20)

project(FxnFileEncryption LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(
    ffxf 
    src/main.cc
    src/FileLoader.cc
    src/FileWriter.cc
)

target_include_directories(ffxf PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

target_compile_options(ffxf PRIVATE
    -Wall
    -Wextra
    -Werror
    -O2
)