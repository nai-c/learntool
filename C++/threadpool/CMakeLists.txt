# 要求cmake的最低版本
cmake_minimum_required(VERSION 3.25)

# 设置项目名称
project(ThreadPool)
# 搜索这个路径下的所有源文件存储到SRC变量中  PROJECT_SOURCE_DIR是cmake 指定的路径
aux_source_directory(${PROJECT_SOURCE_DIR}/src SRC)

# 搜索GLOB目录下的所有满足条件的文件 存储到SRC中 CMAKE_CURRENT_SOURCE_DIR 表示CMakeLists.txt所在路径
file(GLOB SRC_L ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cc)

# 添加头文件指定选项
include_directories(${PROJECT_SOURCE_DIR}/include)


# 设置一个变量SRC_LIST 存储源文件
SET(SRC_LIST main.cc TaskQueue.cc ThreadPool.cc)
# 设置C++的标准 C++11 C++14 C++17 C++20
SET(CMAKE_CXX_STANDARD 11)
# 设置一个绝对路径  相对路径容易造成错误 发布项目时适合用相对路径
SET(HOME /home/looper/develop/larntool/C++/threadpool)
# 将路径设置给 EXECUTABLE_OUTPUT_PATH 就是生成可执行文件的路径 路径不存在会自己创建
SET(EXECUTABLE_OUTPUT_PATH ${HOME}/bin)


# 生成可执行文件  add_executable(可执行文件名 源代码)
add_executable(threadpool ${SRC_L})