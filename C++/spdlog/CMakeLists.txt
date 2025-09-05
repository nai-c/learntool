cmake_minimum_required(VERSION 3.1)
project(my_project)

find_package(spdlog REQUIRED)
find_package(workflow REQUIRED)


add_executable(my_app test.cc)
target_link_libraries(my_app spdlog::spdlog workflow)