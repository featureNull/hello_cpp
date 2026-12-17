#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

// auth.cpp
bool check_token(const std::string& token);

// logger.cpp
void log_info(const std::string& message);
void log_user_message(const std::string& name, const std::string& text);

// parser.cpp
struct ParsedMessage {
	std::string display_name;
	std::string body;
	int priority;
};
ParsedMessage parse_message(const std::string& name, const std::string& text);
int get_priority(const std::string& text);
bool store_tag(const std::string& text, std::size_t tag_len, int index, char value);

// message_store.cpp
struct Entry {
	char* text;
	std::size_t length;
};
class MessageStore {
public:
	MessageStore() = default;
	void add(const std::string& name, const std::string& text);
	std::size_t count() const;
	std::string last_text() const;
	void drop_last();
	std::string describe(const std::string& name) const;
	std::size_t make_batch(std::uint32_t count, std::uint32_t item_size);
	~MessageStore();

private:
	struct Node {
		std::string name;
		Entry* entry;
	};
	Node nodes_[256];
	std::size_t count_ = 0;
	Entry* last_ = nullptr;
};

// file_ops.cpp
bool save_attachment(const std::string& filename, const char* data, std::size_t size);
int archive_attachment(const std::string& filename);
int ping_host(const std::string& host);
