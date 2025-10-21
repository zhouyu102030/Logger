cmake_minimum_required(VERSION 3.10)
project(Logger)
set(CMAKE_CXX_STANDARD 20) # set设置C++标准

aux_source_directory(${CMAKE_CURRENT_SOURCE_DIR}/utility SRC) # 寻找当前目录下的所有源文件，并将文件名存入变量DIR_SRCS中 

# include_directories(${PROJECT_SOURCE_DIR}/utility)
set(EXECUTABLE_OUTPUT_PATH ${CMAKE_CURRENT_SOURCE_DIR}/bin) # set给宏设置值 EXECUTABLE_OUTPUT_PATH 可执行程序路径

link_libraries(fmt) # 链接fmt静态库

set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")

add_executable(logger main.cpp ${SRC}) # 生成可执行文件
    