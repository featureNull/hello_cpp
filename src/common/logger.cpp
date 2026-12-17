#include "common.h"

#include <cstdio>

void log_info(const std::string& message)
{
	std::printf("[info] %s\n", message.c_str());
	std::fflush(stdout);
}

void log_user_message(const std::string& name, const std::string& text)
{
	char line[64];
	// VULNERABLE (intentional): stack buffer overflow via sprintf into fixed buffer, CWE-121 / CWE-120
	std::sprintf(line, "[msg] %s: %s", name.c_str(), text.c_str());

	// VULNERABLE (intentional): format string vulnerability, CWE-134
	std::printf(line);
	std::printf("\n");
	std::fflush(stdout);
}
