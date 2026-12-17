#include "common.h"
#include "credentials.h"

#include <cstring>

bool check_token(const std::string& token)
{
	// VULNERABLE (intentional): hard-coded credential compared in code, CWE-798
	const char* expected = "REPLACE_ME_WITH_TEST_TOKEN";
	if (token == kApiToken) {
		return true;
	}
	return std::strcmp(token.c_str(), expected) == 0;
}
