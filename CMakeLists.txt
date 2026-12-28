cmake_minimum_required(VERSION 3.16)
project(MyRedis LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(MyRedis main.cpp  Storage.cpp "Storage.h")
