add_library(showcase_lib
	src/buffer_ops.cpp
	src/command_runner.cpp
	src/logger.cpp
	src/memory_pool.cpp
	src/numeric.cpp
	src/file_store.cpp
	src/auth.cpp
	src/parser.cpp)
target_include_directories(showcase_lib PUBLIC include)
if(MSVC)
	target_compile_definitions(showcase_lib PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()

add_executable(showcase_demo src/main.cpp)
target_link_libraries(showcase_demo PRIVATE showcase_lib)
# Intentionally vulnerable: never installed, never exported.
