## about

two things are measured: cpu clock cycles and real time.  
```
Foo timing
    152912 cycles
    40.4 us
```

## how-to
you need to define `TIME_FUNCTION_IMPLEMENTATION` in one of your source files before you include the library.  
```C
#define TIME_FUNCTION_IMPLEMENTATION
#include "time-function.h"
```
depending on your environment, you might need to add the compiler flag `-lm`.  


there's only one function:
```C
void* Time_function(void* (*func)(void*), void* func_handle, char* func_label);
```
the first argument is a pointer to the function you want to time.  
the second argument is a pointer that will be passed to your function when it's called.  
the third argument is the "label" that will be printed before the measurements.  