cmake_minimum_required(VERSION 3.10)
project(LinkedHashMap)

set(CMAKE_CXX_STANDARD 14)

file(GLOB SOURCES "*.cpp")

if(SOURCES)
    add_executable(code ${SOURCES})
    target_include_directories(code PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
else()
    file(WRITE dummy.cpp "int main() { return 0; }")
    add_executable(code dummy.cpp)
    target_include_directories(code PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
endif()