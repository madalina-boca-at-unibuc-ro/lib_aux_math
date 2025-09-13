cmake_minimum_required(VERSION 3.10)
project(example_usage LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add the parent include directory
include_directories(../include)

# Create an executable that uses the library
add_executable(usage_example main.cpp)
