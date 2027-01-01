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
    src/KeyDerivation.cc
    src/Encryption.cc
    src/FileHeader.cc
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

find_package(PkgConfig REQUIRED)

pkg_check_modules(SODIUM REQUIRED IMPORTED_TARGET libsodium)

target_link_libraries(ffxf PRIVATE PkgConfig::SODIUM)