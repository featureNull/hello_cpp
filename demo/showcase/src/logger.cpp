#include "showcase/showcase.hpp"

#include <cstdio>

namespace showcase {

void log_message(const char *user_text)
{
	std::printf(user_text); // CWE-134: user-controlled format string
	std::printf("\n");
}

} // namespace showcase
