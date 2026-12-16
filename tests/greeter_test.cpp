// assert() must stay active in every build type (including Release)
#undef NDEBUG
#include <cassert>

#include "greeter.hpp"

int main()
{
	assert(greet("World") == "Hello, World!");
	assert(greet("") == "Hello, !");
	return 0;
}
