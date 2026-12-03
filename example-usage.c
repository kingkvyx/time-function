/*
    compile and run with:
        gcc example-usage.c -lm; ./a.exe
*/

#define TIME_FUNCTION_IMPLEMENTATION
#include "time-function.h"

#include <stdio.h>

void* Foo(void* handle);
void* Bar(void* handle);

int main(void) {

    Time_function(&Foo, 0, "Foo timing");

    int a = 9;
    char* string = Time_function(&Bar, &a, "Bar timing");
    printf(string);

    return 0;
}

void* Foo(void* handle) {
    printf("\nhello chat");
    return 0;
}

void* Bar(void* handle) {
    int* a_p = handle;
    char* buffer = malloc(sizeof (char) * 4096);
    sprintf(buffer, "\na: %d", *a_p);
    return buffer;
}