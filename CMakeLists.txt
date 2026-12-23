# CMake 最低版本要求
cmake_minimum_required(VERSION 3.16)
# 项目名称与编程语言
project(sosoascii LANGUAGES CXX)
# C++ 语言标准
set(CMAKE_CXX_STANDARD 17)
# 不允许降低语言标准
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# 禁用非标准语言扩展
set(CMAKE_CXX_EXTENSIONS OFF)
#定义可执行文件构建目标
add_executable(sosoascii
    main.cpp
    grayscale.cpp
    sampling.cpp
    contrast.cpp
    ascii.cpp
    file.cpp
)