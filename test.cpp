#include <stddef.h>
#include <stdio.h>

struct Example {
    char a;
    int b;
    short c;
};

int main() {
    printf("Offset of a: %zu\n", offsetof(struct Example, a));  // 0
    printf("Offset of b: %zu\n", offsetof(struct Example, b));  // 4
    printf("Offset of c: %zu\n", offsetof(struct Example, c));  // 8
    printf("Total size: %zu\n", sizeof(struct Example));        // 12
    return 0;
}

