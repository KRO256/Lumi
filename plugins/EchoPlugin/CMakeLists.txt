cmake_minimum_required(VERSION 3.10)
project(EchoPlugin LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(EchoPlugin SHARED EchoPlugin.cpp)
target_include_directories(EchoPlugin PRIVATE ../../src)
