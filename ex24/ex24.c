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
    char *in = NULL;
    char tmp[MAX_DATA];
    char *tmp_end = NULL;

    printf("What's your First Name? ");
    int cr = fscanf(stdin, "%50s", you.first_name);
    check(cr == 1, "Failed to read first name.");
    getchar(); // \n

    printf("What's your Last Name? ");
    cr = fscanf(stdin, "%50s", you.last_name);
    check(cr == 1, "Failed to read last name.");
    getchar(); // \n

    printf("How old are you? ");
    in = fgets(tmp, MAX_DATA-1, stdin);
    check(in != NULL, "You have to enter a number.");
    you.age = (int)strtol(tmp, &tmp_end, 10);
    check(tmp_end != tmp, "You have to enter a number.");

    printf("What color are your eyes:\n");
    for(i = 0; i <= OTHER_EYES; i++) {
        printf("%d) %s\n", i+1, EYE_COLOR_NAMES[i]);
    }
    printf("> ");

    int eyes = -1;
    in = fgets(tmp, MAX_DATA-1, stdin);
    check(in != NULL, "You have to enter a number.");
    eyes = (int)strtol(tmp, &tmp_end, 10);
    check(tmp_end != tmp, "You have to enter a number.");

    you.eyes = eyes - 1;
    check(you.eyes <= OTHER_EYES && you.eyes >= 0, "Do it right, that's not an option.");

    printf("How much do you make an hour? ");
    // in = fgets(tmp, MAX_DATA-1, stdin);
    // check(in != NULL, "You have to enter a number.");
    // you.income = strtof(tmp, &tmp_end);
    // check(tmp_end != tmp, "You have to enter a number.");

    int re = scanf("%f", &you.income);
    check(re == 1, "You have to enter a number.");


    printf("----- RESULTS -----\n");

    printf("Name: %s %s\n", you.first_name, you.last_name);
    printf("Age: %d\n", you.age);
    printf("Eyes: %s\n", EYE_COLOR_NAMES[you.eyes]);
    printf("Income: %f\n", you.income);

    return 0;
error:

    return -1;
}