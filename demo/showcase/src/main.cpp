#include "showcase/showcase.hpp"

#include <cstdio>
#include <cstring>

int main(int argc, char **argv)
{
	if (argc < 3) {
		std::puts("usage: showcase_demo <scenario> <arg>  (intentionally vulnerable, do not run!)");
		std::puts("scenarios: copy greet log ping file login token flag");
		return 0;
	}
	const char *scenario = argv[1];
	const char *arg = argv[2];

	if (!std::strcmp(scenario, "copy")) {
		showcase::copy_name(arg);
	} else if (!std::strcmp(scenario, "greet")) {
		showcase::build_greeting(arg);
	} else if (!std::strcmp(scenario, "log")) {
		showcase::log_message(arg);
	} else if (!std::strcmp(scenario, "ping")) {
		return showcase::run_ping(arg);
	} else if (!std::strcmp(scenario, "file")) {
		std::puts(showcase::read_user_file(arg).c_str());
	} else if (!std::strcmp(scenario, "login")) {
		return showcase::check_admin(arg) ? 0 : 1;
	} else if (!std::strcmp(scenario, "token")) {
		std::puts(showcase::make_session_token().c_str());
	} else if (!std::strcmp(scenario, "flag")) {
		return showcase::parse_flag(arg);
	}
	return 0;
}
