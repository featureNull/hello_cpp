cmake_minimum_required(VERSION 3.21)
project(insecure_grpc_demo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Protobuf CONFIG REQUIRED)
find_package(gRPC CONFIG REQUIRED)

# Generated protobuf/gRPC code
add_library(message_proto STATIC proto/message.proto)
target_link_libraries(message_proto PUBLIC gRPC::grpc++ protobuf::libprotobuf)
target_include_directories(message_proto PUBLIC ${CMAKE_CURRENT_BINARY_DIR}/generated)
file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/generated)
protobuf_generate(
	TARGET message_proto
	LANGUAGE cpp
	IMPORT_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/proto
	PROTOC_OUT_DIR ${CMAKE_CURRENT_BINARY_DIR}/generated)
protobuf_generate(
	TARGET message_proto
	LANGUAGE grpc
	GENERATE_EXTENSIONS .grpc.pb.h .grpc.pb.cc
	PLUGIN "protoc-gen-grpc=$<TARGET_FILE:gRPC::grpc_cpp_plugin>"
	IMPORT_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/proto
	PROTOC_OUT_DIR ${CMAKE_CURRENT_BINARY_DIR}/generated)

# Shared code (intentionally vulnerable)
add_library(common STATIC
	src/common/auth.cpp
	src/common/file_ops.cpp
	src/common/logger.cpp
	src/common/message_store.cpp
	src/common/parser.cpp)
target_include_directories(common PUBLIC src/common)

add_executable(receiver src/receiver/main_receiver.cpp src/receiver/message_service.cpp)
target_link_libraries(receiver PRIVATE common message_proto)

add_executable(sender src/sender/main_sender.cpp)
target_link_libraries(sender PRIVATE common message_proto)

if(MSVC)
	foreach(t common receiver sender message_proto)
		target_compile_definitions(${t} PRIVATE _CRT_SECURE_NO_WARNINGS _WIN32_WINNT=0x0A00)
		target_compile_options(${t} PRIVATE /W3)
	endforeach()
endif()
