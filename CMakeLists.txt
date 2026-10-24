cmake_minimum_required(VERSION 3.20)
project(StackBasedCalculator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_subdirectory(core)
add_subdirectory(cli)

enable_testing()
add_subdirectory(tests)

# Enable once the gui folder has a CMakeLists.txt:
# add_subdirectory(gui)
