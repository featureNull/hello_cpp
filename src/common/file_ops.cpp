#include "common.h"

#include <cstdio>
#include <cstdlib>
#include <string>

static const char* kUploadDir = "uploads/";

bool save_attachment(const std::string& filename, const char* data, std::size_t size)
{
	std::string path = std::string(kUploadDir) + filename;
	// VULNERABLE (intentional): path traversal, file name from message is not validated, CWE-22
	FILE* f = std::fopen(path.c_str(), "wb");
	if (!f) {
		return false;
	}
	std::fwrite(data, 1, size, f);
	std::fclose(f);
	return true;
}

int archive_attachment(const std::string& filename)
{
	std::string cmd = "tar -cf archive.tar uploads/" + filename;
	// VULNERABLE (intentional): command injection via system() with user input, CWE-78
	return std::system(cmd.c_str());
}

int ping_host(const std::string& host)
{
	std::string cmd = "ping -n 1 " + host;
#ifndef _WIN32
	cmd = "ping -c 1 " + host;
#endif
	// VULNERABLE (intentional): command injection via popen with user input, CWE-78
#ifdef _WIN32
	FILE* p = _popen(cmd.c_str(), "r");
#else
	FILE* p = popen(cmd.c_str(), "r");
#endif
	if (!p) {
		return -1;
	}
	char buf[128];
	while (std::fgets(buf, sizeof(buf), p)) {
	}
#ifdef _WIN32
	return _pclose(p);
#else
	return pclose(p);
#endif
}
