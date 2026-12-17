#include "showcase/showcase.hpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace showcase {

void use_after_free()
{
	char *p = static_cast<char *>(std::malloc(16));
	if (!p) {
		return;
	}
	std::strcpy(p, "data");
	std::free(p);
	std::printf("%s\n", p); // CWE-416: use after free
}

void double_free()
{
	int *p = new int(42);
	delete p;
	delete p; // CWE-415: double free
}

void mismatched_delete()
{
	int *arr = new int[10];
	arr[0] = 1;
	delete arr; // CWE-762: new[] released with delete
}

void leak_buffer()
{
	char *p = new char[256]; // CWE-401: never released
	std::snprintf(p, 256, "leaked");
	std::puts(p);
}

} // namespace showcase
