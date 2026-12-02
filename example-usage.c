/*
    compile and run with:
        gcc example-usage.c; ./a.exe
*/

#define TIME_FUNCTION_IMPLEMENTATION
#include "time-function.h"

#include <stdint.h>
#include <stdio.h>
#include <inttypes.h>

void* main2(void* handle) {
    uint16_t* a_p = handle;
    uint8_t* buffer = malloc(sizeof (uint8_t) * 4096);
    sprintf(buffer, "\na: %" PRIu16, *a_p);
    return buffer;
}

int main(void) {
    uint16_t a = 9;
    uint8_t* string = Time_function(&main2, &a, "timing");
    printf(string);
    return 0;
}
