// File: ex25_1.c

#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include "dbg.h"

#define MAX_DATA 100

int put_string(char *out_string)
{
    check(out_string != NULL, "Output string is NULL.");

    while(*out_string != '\0')
    {
        int rc = putchar(*out_string);
        check(rc != EOF, "putchar failed.");
        out_string++;
    }
    return 0;

error:
    out_string = NULL;
    return -1;
}

int put_int(int out_int)
{
    char output[MAX_DATA];
    int rc = sprintf(output, "%d", out_int); //C99 not support itoa
    check(rc > 0, "Failed to transfor int.");

    rc = put_string(output);
    check(rc == 0, "Failed to print int.");

    return 0;

error:
    return -1;
}

int out_print(const char *fmt, ...)
{
    int i = 0;
    int rc = 0;
    int out_int = 0;
    char out_char = ' ';
    char *out_string = NULL;

    va_list argp;
    va_start(argp, fmt);

    for(i = 0; fmt[i] != '\0'; i++) {
        if(fmt[i] == '%') {
            i++;
            switch(fmt[i]) {
                case '\0':
                    sentinel("Invalid format, you ended with %%.");
                    break;

                case 'd':
                    out_int = va_arg(argp, int);
                    rc = put_int(out_int);
                    check(rc == 0, "Failed to put int.");
                    break;

                case 'c':
                    out_char = va_arg(argp, int);
                    rc = putchar(out_char);
                    check(rc != EOF, "Failed to put char.");
                    break;

                case 's':
                    out_string = va_arg(argp, char *);
                    rc = put_string(out_string);
                    check(rc == 0, "Failed to put string.");
                    break;

                default:
                    sentinel("Invalid format.");
            }
        } else {
            rc = putchar(fmt[i]);
            check(rc != EOF, "Failed to put char.");
        }
    }

    va_end(argp);
    return 0;

error:
    va_end(argp);
    return -1;
}



int main(int argc, char *argv[])
{
    char first_name[MAX_DATA];
    char initial;
    char last_name[MAX_DATA];
    int age;

    printf("What's your first name?\n");
    scanf("%s", first_name);
    check(first_name != NULL, "Failed to read first name.\n");

    printf("What's your initial?\n");
    scanf(" %c", &initial);
    check(initial != '\n', "Failed to read initial.");

    printf("What's your last name?\n");
    scanf("%s", last_name);
    check(last_name != NULL, "Failed to read last name.");

    printf("How old are you?\n");
    scanf("%d", &age);
    check(age > 0, "You have to be born to use this program.");

    

    out_print("---- RESULTS ----\n");
    out_print("Name: %s %s\n", first_name, last_name);
    out_print("Initial: '%c'\n", initial);
    out_print("Age: %d\n", age);

    return 0;
error:
    return -1;
}