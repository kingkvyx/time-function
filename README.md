## about

a library for timing functions in your code to see how long they take to execute.  
two things are measured: cpu clock cycles and seconds/ms/us/ns.  
```C
foo timing
    31806 cycles
    8.50 us    (+/- 100 ns)
```

## how-to
because this is a header-only library, you need to define `TIME_FUNCTION_IMPLEMENTATION` in one of your source files before you include the library.  
```C
#define TIME_FUNCTION_IMPLEMENTATION
#include "time-function.h"
```


there's only one function:
```C
void* Time_function(void* (*func)(void*), void* func_handle, char* func_label);
```
the first argument is a pointer to the function you want to time.  
the second argument is a pointer that will be passed to your function when it's called.  
the third argument is the "label" that will be printed before the measurements.  