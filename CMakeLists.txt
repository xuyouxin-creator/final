cmake_minimum_required(VERSION 3.10)
project(FinanceTracker LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Add source files
file(GLOB SOURCES "src/*.cpp" "src/*.h")

add_executable(FinanceTracker ${SOURCES})

# Ensure data directory exists in execution path, or just use relative paths
# Target compiler flags
if(MSVC)
    target_compile_options(FinanceTracker PRIVATE /W4)
else()
    target_compile_options(FinanceTracker PRIVATE -Wall -Wextra)
endif()
