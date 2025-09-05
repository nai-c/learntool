# 指定所需的最低 CMake 版本
cmake_minimum_required(VERSION 3.22)

# 设置项目名称和使用的编程语言
project(GrpcClient LANGUAGES CXX)

# 将当前目录添加到 include 路径中
set(CMAKE_INCLUDE_CURRENT_DIR ON)

# 设置 C++ 标准为 C++17
set(CMAKE_CXX_STANDARD 17)

# 强制要求使用所设置的 C++ 标准
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找并配置线程库
find_package(Threads REQUIRED)

# 设置 Protobuf 模块兼容性为 TRUE
set(protobuf_MODULE_COMPATIBLE TRUE)

# 查找并配置 Protobuf 库
find_package(Protobuf CONFIG REQUIRED)

# 打印 Protobuf 版本信息
message(STATUS "Using protobuf ${Protobuf_VERSION}")

# 设置 Protobuf 库变量
set(_PROTOBUF_LIBPROTOBUF protobuf::libprotobuf)

# 设置 gRPC reflection 库变量
set(_REFLECTION gRPC::grpc++_reflection)

# 查找并配置 gRPC 库
find_package(gRPC CONFIG REQUIRED)

# 打印 gRPC 版本信息
message(STATUS "Using gRPC ${gRPC_VERSION}")

# 设置 gRPC++ 库变量
set(_GRPC_GRPCPP gRPC::grpc++)

# 添加可执行文件和源文件
file(GLOB SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/*.cc)

# 设置源文件变量
file(GLOB PBSOURCES ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)

# 设置一个绝对路径  相对路径容易造成错误 发布项目时适合用相对路径
SET(HOME /home/looper/develop/larntool/C++/asio/day07)

# 将路径设置给 EXECUTABLE_OUTPUT_PATH 就是生成可执行文件的路径 路径不存在会自己创建
SET(EXECUTABLE_OUTPUT_PATH ${HOME}/bin)

# 添加可执行文件并将源文件添加到其中
add_executable(GrpcClient ${SOURCES} ${PBSOURCES})

# 链接 gRPC、gRPC reflection 和 Protobuf 库
target_link_libraries(GrpcClient ${_REFLECTION} ${_GRPC_GRPCPP} ${_PROTOBUF_LIBPROTOBUF})
