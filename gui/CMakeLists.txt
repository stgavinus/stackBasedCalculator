include(FetchContent)

# wxWidgets: native-looking GUI toolkit, downloaded and built at configure/build time.
# The release tarball already bundles wxWidgets' own third-party libraries.
# wxWidgets 3.2 declares an old cmake_minimum_required that CMake 4+ rejects.
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
set(wxBUILD_CXX_STANDARD 17 CACHE STRING "" FORCE)
set(wxBUILD_SHARED OFF CACHE BOOL "" FORCE)
set(wxBUILD_SAMPLES OFF CACHE STRING "" FORCE)
set(wxBUILD_TESTS OFF CACHE STRING "" FORCE)
set(wxBUILD_DEMOS OFF CACHE BOOL "" FORCE)
set(wxBUILD_INSTALL OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    wxWidgets
    URL https://github.com/wxWidgets/wxWidgets/releases/download/v3.2.9/wxWidgets-3.2.9.tar.bz2
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
# wxWidgets needs compiler extensions (e.g. memset_s on macOS); the project default turns them off.
set(CMAKE_CXX_EXTENSIONS ON)
FetchContent_MakeAvailable(wxWidgets)
# Only build the wx libraries calculator_gui links (core, base), not every optional one.
set_property(DIRECTORY ${wxwidgets_SOURCE_DIR} PROPERTY EXCLUDE_FROM_ALL ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(calculator_gui MACOSX_BUNDLE WIN32 main.cpp)
target_link_libraries(calculator_gui PRIVATE core wx::core wx::base)
