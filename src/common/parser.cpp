#include "common.h"

#include <cstdlib>
#include <cstring>

ParsedMessage parse_message(const std::string& name, const std::string& text)
{
	char display[32];
	// VULNERABLE (intentional): stack buffer overflow via strcpy of RPC input, CWE-121 / CWE-120
	std::strcpy(display, name.c_str());

	ParsedMessage result;
	result.display_name = display;
	result.body = text;
	result.priority = get_priority(text);
	return result;
}

int get_priority(const std::string& text)
{
	int priority;
	if (!text.empty() && text[0] == '!') {
		priority = 1;
	} else if (text.empty() || text[0] != '/') {
		priority = 0;
	}
	// VULNERABLE (intentional): uninitialized variable is read for text starting with '/', CWE-457
	return priority;
}

bool store_tag(const std::string& text, std::size_t tag_len, int index, char value)
{
	char* tag = static_cast<char*>(std::malloc(tag_len + 1));
	if (!tag) {
		return false;
	}
	std::memset(tag, 0, tag_len + 1);
	std::memcpy(tag, text.data(), text.size() < tag_len ? text.size() : tag_len);
	// VULNERABLE (intentional): heap out-of-bounds write, index from message is not validated, CWE-787
	tag[index] = value;
	std::free(tag);
	return true;
}
