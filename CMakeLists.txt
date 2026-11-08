cmake_minimum_required(VERSION 3.15...4.11) 

project(Rock-Paper-Scissors VERSION 1.0 
		DESCRIPTION "Rock-Paper-Scissors game" 
		LANGUAGES CXX)
		

set(CMAKE_CXX_FLAGS "-Wall")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/build/bin")

add_subdirectory(src)

enable_testing()
add_subdirectory(tests)