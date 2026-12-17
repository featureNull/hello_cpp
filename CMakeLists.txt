cmake_minimum_required(VERSION 3.21)
project(hello_cpp VERSION 0.1.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(HELLO_CPP_VULNERABLE_DEMO "Build the intentionally vulnerable CodeQL demo" ON)
option(HELLO_CPP_SHOWCASE "Build the intentionally vulnerable multi-file showcase" ON)

add_library(hello_lib src/greeter.cpp)
target_include_directories(hello_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
if(MSVC)
    target_compile_options(hello_lib PRIVATE /W4)
else()
    target_compile_options(hello_lib PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(hello_cpp src/main.cpp)
target_link_libraries(hello_cpp PRIVATE hello_lib)
if(MSVC)
    target_compile_options(hello_cpp PRIVATE /W4)
else()
    target_compile_options(hello_cpp PRIVATE -Wall -Wextra -Wpedantic)
endif()

enable_testing()
add_subdirectory(tests)

if(HELLO_CPP_VULNERABLE_DEMO)
    add_subdirectory(demo/vulnerable)
endif()

if(HELLO_CPP_SHOWCASE)
    add_subdirectory(demo/showcase)
endif()

# Only the clean library and executable are installed; the demo never is.
install(TARGETS hello_cpp RUNTIME DESTINATION bin)
