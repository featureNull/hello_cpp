/*
 * DEMO ONLY: this file contains deliberately vulnerable code so that CodeQL
 * has findings to report. Never run it with untrusted input, never reuse it.
 */
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void buffer_overflow(const char *input)
{
	char buf[16];
	char msg[32];
	// INTENTIONALLY VULNERABLE (CodeQL demo) - CWE-120: buffer overflow
	strcpy(buf, input);
	// INTENTIONALLY VULNERABLE (CodeQL demo) - CWE-120: buffer overflow
	sprintf(msg, "Hello, %s!", input);
	printf("%s %s\n", buf, msg);
}

static void command_injection(const char *input)
{
	char cmd[256];
	snprintf(cmd, sizeof cmd, "echo %s", input);
	// INTENTIONALLY VULNERABLE (CodeQL demo) - CWE-78: command injection
	system(cmd);
}

static void format_string(const char *input)
{
	// INTENTIONALLY VULNERABLE (CodeQL demo) - CWE-134: format string
	printf(input);
	printf("\n");
}

static void use_after_free(const char *input)
{
	char *p = malloc(strlen(input) + 1);
	if (!p)
		return;
	strcpy(p, input);
	free(p);
	// INTENTIONALLY VULNERABLE (CodeQL demo) - CWE-416: use after free
	printf("%s\n", p);
}

static void integer_overflow(const char *input)
{
	unsigned int count = (unsigned int)strtoul(input, NULL, 10);
	// INTENTIONALLY VULNERABLE (CodeQL demo) - CWE-190: integer overflow before malloc
	unsigned int size = count * 4096u;
	char *data = malloc(size);
	if (!data)
		return;
	memset(data, 0, size);
	free(data);
}

int main(int argc, char *argv[])
{
	if (argc < 3)
	{
		fprintf(stderr,
				"usage: %s <overflow|cmd|format|uaf|int> <input>\n"
				"DEMO ONLY - intentionally vulnerable, do not run with untrusted input.\n",
				argv[0]);
		return 1;
	}
	if (strcmp(argv[1], "overflow") == 0)
		buffer_overflow(argv[2]);
	else if (strcmp(argv[1], "cmd") == 0)
		command_injection(argv[2]);
	else if (strcmp(argv[1], "format") == 0)
		format_string(argv[2]);
	else if (strcmp(argv[1], "uaf") == 0)
		use_after_free(argv[2]);
	else if (strcmp(argv[1], "int") == 0)
		integer_overflow(argv[2]);
	return 0;
}
