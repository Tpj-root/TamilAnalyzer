cmake_minimum_required(VERSION 3.16)

project(TamilAnalyzer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(analyzer
    main.cpp
    TamilAnalyzer.cpp
)

target_include_directories(analyzer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})