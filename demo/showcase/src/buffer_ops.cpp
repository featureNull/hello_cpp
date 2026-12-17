#include "showcase/showcase.hpp"

#include <cstdio>
#include <cstring>

namespace showcase {

void copy_name(const char *input)
{
	char name[16];
	std::strcpy(name, input); // CWE-120: unbounded copy
	std::printf("name=%s\n", name);
}

void build_greeting(const char *name)
{
	char out[32];
	std::sprintf(out, "Hello, %s!", name); // CWE-120/CWE-787: unbounded sprintf
	std::puts(out);
}

void fill_buffer(const char *src, std::size_t len)
{
	char buf[8];
	for (std::size_t i = 0; i <= sizeof(buf); ++i) { // off-by-one: writes buf[8]
		buf[i] = i < len ? src[i] : '\0';
	}
	std::printf("%.8s\n", buf);
}

} // namespace showcase
