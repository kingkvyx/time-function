#ifndef TIME_FUNCTION_H_
#define TIME_FUNCTION_H_

#include <stdint.h>
#include <stdio.h>
#include <inttypes.h>
#include <math.h>
#include <time.h> /* for clock_gettime(). i thought i read there was some portability issue with this header or this function though */
#include <x86intrin.h> /* for __rdtsc(). i think this doesn't work if you're not using gcc */
/* TODO: change the header file (and functions) if we can't use x86intrin.h
     #ifndef __GNUC__
*/

void* Time_function(void* (*func)(void*), void* func_handle, uint8_t* func_label);

#endif /* TIME_FUNCTION_H_ */

#ifdef TIME_FUNCTION_IMPLEMENTATION

const uint8_t* Time_function__time_denominations[5] = { "ns", "us", "ms", "s" };

void* Time_function(void* (*func)(void*), void* func_handle, uint8_t* func_label) {
	uint64_t cpu_cycles_timer_start;
	uint64_t cpu_cycles_timer_end;
	struct timespec wall_clock_timer_start;
	struct timespec wall_clock_timer_end;
	int64_t timer_nanoseconds;
	double f_timer_nanoseconds;
	float f_timer_scaled_by_denomination;
	int32_t timer_logarithm;
	int32_t timer_logarithm_1000;

	void* func_return_value;

    clock_gettime(CLOCK_REALTIME, &wall_clock_timer_start);
    cpu_cycles_timer_start = __rdtsc();

    func_return_value = func(func_handle);

    cpu_cycles_timer_end = __rdtsc();
    clock_gettime(CLOCK_REALTIME, &wall_clock_timer_end);

    /* probably accurate within 10 cycles */
    printf("\n%s\n    %" PRIu64 " cycles", func_label, cpu_cycles_timer_end - cpu_cycles_timer_start);

    timer_nanoseconds = (int64_t)(wall_clock_timer_end.tv_sec - wall_clock_timer_start.tv_sec) * 1000000000;
    timer_nanoseconds += wall_clock_timer_end.tv_nsec - wall_clock_timer_start.tv_nsec;
    f_timer_nanoseconds = (double)timer_nanoseconds;
    if (timer_nanoseconds < 100000000000) { /* 100 seconds */
        timer_logarithm = (int32_t)log10(f_timer_nanoseconds);
        timer_logarithm_1000 = timer_logarithm / 3;
        f_timer_scaled_by_denomination = (float)(f_timer_nanoseconds / pow(1000, timer_logarithm_1000));
        timer_logarithm -= timer_logarithm_1000 * 3;
        /* accurate within 100 nanoseconds */
        printf("\n    %.*f %s", 2 - timer_logarithm, f_timer_scaled_by_denomination, Time_function__time_denominations[timer_logarithm_1000]);
        if (timer_nanoseconds < 10000) {
//            printf("    (accurate within 100 ns)");
//            printf("    (100 ns margin of error)");
            printf("    (+/- 100 ns)");
//            printf("    (+- 100 ns)");
        }
    } else {
        printf("\n    %.0f s", f_timer_nanoseconds / 1000000000);
    }

    return func_return_value;
}

#endif /* TIME_FUNCTION_IMPLEMENTATION */
