#include "greeter.hpp"

std::string greet(std::string_view name)
{
	std::string result = "Hello, ";
	result += name;
	result += "!";
	return result;
}
