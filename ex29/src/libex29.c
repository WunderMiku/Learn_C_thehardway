// File: src/libex29.c

#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "dbg.h"

#define MAX_BUFFER 1000


int print_a_message(const char *msg, int len)
{
	check(msg != NULL, "msg cannot be NULL");
    printf("A STRING: %s\n", msg);

    return 0;

	error:
	return -1;
}


int uppercase(const char *msg, int len)
{
	check(msg != NULL, "msg cannot be NULL");
	check(len > 0, "len not valid: %d", len);
	check(len < MAX_BUFFER, "len must be less than %d", MAX_BUFFER);

    // BUG: \0 termination problems
    for(int i = 0; i < len; i++) {
        printf("%c", toupper(msg[i]));
    }

    printf("\n");

    return 0;

	error:
	return -1;
}

int lowercase(const char *msg, int len)
{
	check(msg != NULL, "msg cannot be NULL");
	check(len > 0, "len not valid: %d", len);
	check(len < MAX_BUFFER, "len must be less than %d", MAX_BUFFER);

	
    // BUG: \0 termination problems
    for(int i = 0; i < len; i++) {
        printf("%c", tolower(msg[i]));
    }

    printf("\n");

    return 0;

	error:
	return -1;
}

int fail_on_purpose(const char *msg, int len)
{
    return 1;
}