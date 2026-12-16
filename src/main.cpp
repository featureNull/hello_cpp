#include <iostream>

#include "greeter.hpp"

int main(int argc, char *argv[])
{
	const char *name = argc > 1 ? argv[1] : "World";
	std::cout << greet(name) << '\n';
	return 0;
}
