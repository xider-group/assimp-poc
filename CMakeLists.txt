cmake_minimum_required(VERSION 3.10)

project(assimp-poc-base)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(VulkanBase
    GIT_REPOSITORY https://github.com/etib-corp/VulkanBase.git
    GIT_TAG        main
    GIT_SHALLOW TRUE
    GIT_PROGRESS TRUE
)
FetchContent_MakeAvailable(VulkanBase)

FetchContent_Declare(assimp
    GIT_REPOSITORY https://github.com/assimp/assimp.git
    GIT_TAG        v6.0.4
    GIT_SHALLOW TRUE
    GIT_PROGRESS TRUE
)
FetchContent_MakeAvailable(assimp)

set(SHADERS_PATH "${VulkanBase_SOURCE_DIR}/compiled_shaders")


set(VULKANBASE_HEADERS_DIR ${VulkanBase_SOURCE_DIR}/headers)
set(ASSIMP_HEADERS_DIR ${assimp_SOURCE_DIR}/include)

include_directories(headers)

file(GLOB_RECURSE SOURCES "sources/*.cpp")
file(GLOB_RECURSE HEADERS "headers/*.hpp")

add_library(${PROJECT_NAME} SHARED ${SOURCES} ${HEADERS})

target_link_libraries(${PROJECT_NAME} PUBLIC VulkanBase)
target_link_libraries(${PROJECT_NAME} PUBLIC assimp)

# Configure public interface
target_include_directories(${PROJECT_NAME}
    PUBLIC
        $<BUILD_INTERFACE:${VULKANBASE_HEADERS_DIR}>
        # $<BUILD_INTERFACE:${ASSIMP_HEADERS_DIR}>
        $<INSTALL_INTERFACE:include>
)

# Automatically discover and add all usecases subdirectories
file(GLOB USECASES RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/usecases/*)

foreach(dir ${USECASES})
    if(IS_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/${dir} AND EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${dir}/CMakeLists.txt)
        message(STATUS "Found usecase directory: ${dir}")
        add_subdirectory(${dir})
    endif()
endforeach()