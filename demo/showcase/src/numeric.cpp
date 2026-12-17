#include "showcase/showcase.hpp"

#include <cstdlib>

namespace showcase {

void *alloc_records(unsigned int count, unsigned int record_size)
{
	unsigned int total = count * record_size; // CWE-190: overflow before allocation
	return std::malloc(total);
}

int average(int total, int count)
{
	return total / count; // CWE-369: count may be zero
}

int scale(int value, int factor)
{
	return value * factor; // CWE-190: signed overflow
}

} // namespace showcase
