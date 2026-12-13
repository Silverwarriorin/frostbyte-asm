cmake_minimum_required(VERSION 3.13)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

project(frostbyte-asm VERSION 0.1)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


add_executable(frostbyte-asm 
    ./src/main.cxx
    ./src/log.cxx
    ./src/assembler.cxx
    ./src/utils.cxx
    ./src/tokenizer.cxx)

target_include_directories(frostbyte-asm PUBLIC
    ./lib/argparse
    ./lib/termcolor
    ./src)

target_compile_options(frostbyte-asm PRIVATE -Wall -Wextra -Wpedantic)






