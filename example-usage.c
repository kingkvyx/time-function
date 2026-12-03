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
    int* p_value = Time_function(&Bar, &a, "Bar timing");
    printf("\nvalue: %d", *p_value);

    return 0;
}

void* Foo(void*) {
    printf("\nhello chat");
    return 0;
}

void* Bar(void* handle) {
    int* p_a = handle;

    static int value;
    value = *p_a + 5;
    return &value;
}