cmake_minimum_required(VERSION 3.10)
project(Lumi VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# SDL2とSDL_ttfを探す
find_package(SDL2 REQUIRED)
find_package(SDL2_ttf REQUIRED)

include_directories(${SDL2_INCLUDE_DIRS} ${SDL2_TTF_INCLUDE_DIRS})
link_libraries(${SDL2_LIBRARIES} ${SDL2_TTF_LIBRARIES})

# コアのソース
file(GLOB_RECURSE CORE_SOURCES "src/core/*.cpp")
file(GLOB_RECURSE GUI_SOURCES   "src/gui/*.cpp")
list(APPEND ALL_SOURCES src/main.cpp ${CORE_SOURCES} ${GUI_SOURCES})

add_executable(Lumi ${ALL_SOURCES})
target_include_directories(Lumi PRIVATE src)
target_link_libraries(Lumi PRIVATE SDL2::SDL2 SDL2_ttf::SDL2_ttf)

# プラグインディレクトリ
add_subdirectory(plugins/GainPlugin)
add_subdirectory(plugins/EchoPlugin)

# 実行時にassets/を参照するためビルド後コピー
add_custom_command(TARGET Lumi POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/assets ${CMAKE_BINARY_DIR}/assets)