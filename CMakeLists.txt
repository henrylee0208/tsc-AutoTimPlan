cmake_minimum_required(VERSION 3.10)

project(TSC_TAOYUAN)

# 設置 C++ 標準 set(CMAKE_CXX_STANDARD 17)

include_directories(include)
include_directories(lib)



file(GLOB SOURCES "src/*.cpp")

add_executable( TSC_TAOYUAN_YanpingZhshan
                "main/main_YanpingZhshan.cpp"
                ${SOURCES})