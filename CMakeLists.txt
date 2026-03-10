set(CMAKE_CXX_COMPILER "/usr/bin/g++")
set(CMAKE_CXX_FLAGS "-fsanitize=address")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
cmake_minimum_required(VERSION 3.29)
project(la2cpp)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(LA2CPP_SRC_DIR ${PROJECT_SOURCE_DIR}/src/include)
include_directories(${LA2CPP_SRC_DIR})

enable_testing()

add_executable(main main.cpp)

target_link_libraries(
	main
	parser
	lexer
)

add_subdirectory(src)
add_subdirectory(test)
