#include <stdio.h>
#include <stdlib.h>
#include "dbg.h"

#define MAX_DATA 100

typedef enum EyeColor {
    BLUE_EYES, GREEN_EYES, BROWN_EYES,
    BLACK_EYES, OTHER_EYES
} EyeColor;

const char *EYE_COLOR_NAMES[] = {
    "Blue", "Green", "Brown", "Black", "Other"
};

typedef struct Person {
    int age;
    char first_name[MAX_DATA];
    char last_name[MAX_DATA];
    EyeColor eyes;
    float income;
} Person;

int main(int argc, char *argv[])
{
    Person you = {.age = 0};
    int i = 0;
    int cr = 0;
    char *line = NULL, *line_end = NULL;
    size_t len = 0;
    
    printf("What's your First Name? ");
    cr = getline(&line, &len, stdin);
    check(cr != -1, "You have to enter a first name.");
    check_mem(line);
    cr = sscanf(line, "%50s", you.first_name);
    check(cr == 1, "Failed to read first name.");

    free(line);
    line = NULL; 

    printf("What's your Last Name? ");
    cr = getline(&line, &len, stdin);
    check(cr != -1, "You have to enter a last name.");
    check_mem(line);
    cr = sscanf(line, "%50s", you.last_name);
    check(cr == 1, "Failed to read last name.");
    
    free(line);
    line = NULL; 

    printf("How old are you? ");
    cr = getline(&line, &len, stdin);
    check(cr != -1, "You have to enter an age.");
    check_mem(line);
    you.age = (int)strtol(line, &line_end, 10);
    check(line_end != line, "You have to enter a number.");

    free(line);
    line = NULL;

    printf("What color are your eyes:\n");
    for(i = 0; i <= OTHER_EYES; i++) {
        printf("%d) %s\n", i+1, EYE_COLOR_NAMES[i]);
    }
    printf("> ");

    int eyes = -1;
    cr = getline(&line, &len, stdin);
    check(cr != -1, "You have to enter a number.");
    check_mem(line);
    eyes = (int)strtol(line, &line_end, 10);

    check(line_end != line, "You have to enter a number.");

    you.eyes = eyes - 1;
    check(you.eyes <= OTHER_EYES && you.eyes >= 0, "Do it right, that's not an option.");

    free(line);
    line = NULL;

    printf("How much do you make an hour? ");
    cr = getline(&line, &len, stdin);
    check(cr != -1, "You have to enter a number.");
    you.income = strtof(line, &line_end);
    check(line_end != line, "You have to enter a number.");

    free(line);
    line = NULL;


    printf("----- RESULTS -----\n");

    printf("Name: %s %s\n", you.first_name, you.last_name);
    printf("Age: %d\n", you.age);
    printf("Eyes: %s\n", EYE_COLOR_NAMES[you.eyes]);
    printf("Income: %f\n", you.income);

    return 0;
error:
    return -1;
}