cmake_minimum_required(VERSION 3.20)
project(StackBasedCalculator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_subdirectory(core)
add_subdirectory(cli)

# Enable these once the folders have a CMakeLists.txt:
# enable_testing()
# add_subdirectory(tests)
# add_subdirectory(gui)
