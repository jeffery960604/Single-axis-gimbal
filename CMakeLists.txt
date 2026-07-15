cmake_minimum_required(VERSION 3.10)
project(SingleAxisGimbal VERSION 1.0.0 LANGUAGES CXX)

# Require C++11 standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Define the simulation executable
add_executable(gimbal_sim main.cpp)

# Include directories
target_include_directories(gimbal_sim PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
