#include "showcase/showcase.hpp"

#include <cstdlib>
#include <ctime>

namespace showcase {

static const char *const kAdminPassword = "SuperSecret123!"; // CWE-798: hard-coded credential

bool check_admin(const std::string &password)
{
	return password == kAdminPassword;
}

std::string make_session_token()
{
	std::srand(static_cast<unsigned>(std::time(nullptr))); // CWE-338: predictable seed
	std::string token;
	for (int i = 0; i < 16; ++i) {
		token += "0123456789abcdef"[std::rand() % 16]; // CWE-338: rand() for secrets
	}
	return token;
}

} // namespace showcase
