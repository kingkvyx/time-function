/*
    compile and run with:
        gcc example-usage.c; ./a.exe
*/

#define TIME_FUNCTION_IMPLEMENTATION
#include "time-function.h"

#include <stdio.h>

void* Foo(void* handle) {
    int* a_p = handle;
    char* buffer = malloc(sizeof (char) * 4096);
    sprintf(buffer, "\na: %d", *a_p);
    return buffer;
}

int main(void) {
    int a = 9;
    char* string = Time_function(&Foo, &a, "foo timing");
    printf(string);
    return 0;
}
