#pragma once

#include <cstddef>
#include <string>
#include <string_view>

// Intentionally vulnerable demo API. See ../../README.md for the expected findings.
namespace showcase {

// buffer_ops.cpp
void copy_name(const char *input);
void build_greeting(const char *name);
void fill_buffer(const char *src, std::size_t len);

// command_runner.cpp
int run_ping(const std::string &host);
std::string read_command_output(const std::string &cmd);

// logger.cpp
void log_message(const char *user_text);

// memory_pool.cpp
void use_after_free();
void double_free();
void mismatched_delete();
void leak_buffer();

// numeric.cpp
void *alloc_records(unsigned int count, unsigned int record_size);
int average(int total, int count);
int scale(int value, int factor);

// file_store.cpp
std::string read_user_file(const std::string &filename);
bool write_if_writable(const char *path, const char *data);

// auth.cpp
bool check_admin(const std::string &password);
std::string make_session_token();

// parser.cpp
int parse_flag(const std::string &text);
int first_char_value(const char *text);
std::string_view dangling_view();
const std::string &dangling_reference();

} // namespace showcase
