#include "showcase/showcase.hpp"

namespace showcase {

int parse_flag(const std::string &text)
{
	int value; // CWE-457: stays uninitialized for unknown input
	if (text == "on") {
		value = 1;
	} else if (text == "off") {
		value = 0;
	}
	return value;
}

int first_char_value(const char *text)
{
	const char *p = text;
	if (text == nullptr) {
		p = nullptr;
	}
	return *p; // CWE-476: null dereference when text is null
}

std::string_view dangling_view()
{
	std::string temp = "temporary";
	return std::string_view(temp); // CWE-562: view of destroyed local
}

const std::string &dangling_reference()
{
	std::string local = "local";
	return local; // CWE-562: reference to local
}

} // namespace showcase
