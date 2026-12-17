#include "showcase/showcase.hpp"

#include <cstdio>
#include <cstdlib>

namespace showcase {

int run_ping(const std::string &host)
{
	std::string cmd = "ping " + host;
	return std::system(cmd.c_str()); // CWE-78: command injection
}

std::string read_command_output(const std::string &cmd)
{
	std::string result;
#ifdef _WIN32
	FILE *pipe = _popen(cmd.c_str(), "r"); // CWE-78
#else
	FILE *pipe = popen(cmd.c_str(), "r"); // CWE-78
#endif
	if (!pipe) {
		return result;
	}
	char line[128];
	while (std::fgets(line, sizeof(line), pipe)) {
		result += line;
	}
#ifdef _WIN32
	_pclose(pipe);
#else
	pclose(pipe);
#endif
	return result;
}

} // namespace showcase
