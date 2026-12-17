#include "showcase/showcase.hpp"

#include <cstdio>
#include <fstream>
#include <sstream>

#ifdef _WIN32
#include <io.h>
#define SHOWCASE_ACCESS _access
#define SHOWCASE_W_OK 2
#else
#include <unistd.h>
#define SHOWCASE_ACCESS access
#define SHOWCASE_W_OK W_OK
#endif

namespace showcase {

std::string read_user_file(const std::string &filename)
{
	std::ifstream in("data/" + filename); // CWE-22: "../" not rejected
	std::stringstream ss;
	ss << in.rdbuf();
	return ss.str();
}

bool write_if_writable(const char *path, const char *data)
{
	if (SHOWCASE_ACCESS(path, SHOWCASE_W_OK) != 0) { // CWE-367: check ...
		return false;
	}
	FILE *f = std::fopen(path, "w"); // ... then use (TOCTOU)
	if (!f) {
		return false;
	}
	std::fputs(data, f);
	std::fclose(f);
	return true;
}

} // namespace showcase
