#include <stdio.h>
#include <stdlib.h>

#define TEST_COUNT 1

int test_1(void) {
    printf("Hello, test!\n");
    return EXIT_SUCCESS;
}

int main() {

    int (*tests[TEST_COUNT])(void) = {
        test_1
    };

    for (int i = 0; i < TEST_COUNT; i++) {
        int status = tests[i]();
    }

    printf("Hello, World!\n");
    return EXIT_SUCCESS;
}