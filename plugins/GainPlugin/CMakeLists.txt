cmake_minimum_required(VERSION 3.10)
project(GainPlugin LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(GainPlugin SHARED GainPlugin.cpp)
target_include_directories(GainPlugin PRIVATE ../../src)# IAudioPlugin.hのため
# プラグインはSDLに依存しないのでリンク不要