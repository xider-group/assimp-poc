cmake_minimum_required(VERSION 3.10)
project(my-poc)      # Replace 'my-poc' with your project name

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(headers)

file(GLOB_RECURSE SOURCES "sources/*.cpp" "main.cpp")
file(GLOB_RECURSE HEADERS "headers/*.hpp")

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})