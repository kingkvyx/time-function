/*
MIT NON-AI License

Copyright (c) 2026, kingkvyx

Permission is hereby granted, free of charge, to any person obtaining a copy of the software and associated documentation files (the "Software"),
to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense,
and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions.

The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.

In addition, the following restrictions apply:

1. The Software and any modifications made to it may not be used for the purpose of training or improving machine learning algorithms,
including but not limited to artificial intelligence, natural language processing, or data mining. This condition applies to any derivatives,
modifications, or updates based on the Software code. Any usage of the Software in an AI-training dataset is considered a breach of this License.

2. The Software may not be included in any dataset used for training or improving machine learning algorithms,
including but not limited to artificial intelligence, natural language processing, or data mining.

3. Any person or organization found to be in violation of these restrictions will be subject to legal action and may be held liable
for any damages resulting from such use.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE
OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
*/

#ifndef TIME_FUNCTION_H_
#define TIME_FUNCTION_H_

#include <stdint.h>
#include <stdio.h>
#include <inttypes.h>
#include <time.h> /* for clock_gettime(). i thought i read there was some portability issue with this header or this function though */
#include <x86intrin.h> /* for __rdtsc(). i think this doesn't work if you're not using gcc */
/* TODO: change the header file (and functions) if we can't use x86intrin.h
     #ifndef __GNUC__
*/
/* TODO: change at what threshold real time is estimated based on the operating system, because i've heard linux timings can be more granular than windows */

void* Time_function(void* (*func)(void*), void* func_handle, char* func_label);

#endif /* TIME_FUNCTION_H_ */

#ifdef TIME_FUNCTION_IMPLEMENTATION

const float time_function__assumed_cpu_clock_speed = 4500; /* the unit is megahertz (MHz) */
/*
    feel free to change time_function__assumed_cpu_clock_speed.
    it's only used for estimating times lower than 1 microsecond.
    TODO (maybe): estimate or query cpu clock speed
*/

const char* time_function__time_denominations[4] = { "ns", "us", "ms", "s" };
const float time_function__pow_1000_lookup_table[5] = { 1, 1000, 1000000, 1000000000, 1000000000000 };

double Time_function__fyl2x(double anti_logarithm, double multiplier) {
    double result;
    asm ("fyl2x" : "=t" (result) : "0" (anti_logarithm), "u" (multiplier));
    return result;
}
double Time_function__log10(double anti_logarithm) {
    /* change of base formula */
    return Time_function__fyl2x(anti_logarithm, 1 / 3.32192809); // 3.32192809 is the base-2 logarithm of 10
}

void* Time_function(void* (*func)(void*), void* func_handle, char* func_label) {
	uint64_t cpu_cycles_timer_start;
	uint64_t cpu_cycles_timer_end;
	uint64_t cpu_cycles;
	struct timespec wall_clock_timer_start;
	struct timespec wall_clock_timer_end;
	int64_t timer_nanoseconds;
	double f_timer_nanoseconds;
	float f_timer_scaled_by_denomination;
	int32_t timer_logarithm;
	int32_t timer_logarithm_1000;
	uint64_t rdtsc_timestamp_before_wall_clock_timer_start;
	uint64_t rdtsc_timestamp_after_wall_clock_timer_end;
	uint64_t clock_gettime_1_duration;
	uint64_t clock_gettime_2_duration;
	double clock_gettime_lesser_duration;

	void* func_return_value;

    rdtsc_timestamp_before_wall_clock_timer_start = __rdtsc();
    clock_gettime(CLOCK_REALTIME, &wall_clock_timer_start);
    cpu_cycles_timer_start = __rdtsc();

    func_return_value = func(func_handle);

    cpu_cycles_timer_end = __rdtsc();
    clock_gettime(CLOCK_REALTIME, &wall_clock_timer_end);
    rdtsc_timestamp_after_wall_clock_timer_end = __rdtsc();

    /* probably accurate within 20 cycles */
    cpu_cycles = cpu_cycles_timer_end - cpu_cycles_timer_start;
    printf("\n%s\n    %" PRIu64 " cycles", func_label, cpu_cycles);

    timer_nanoseconds = (int64_t)(wall_clock_timer_end.tv_sec - wall_clock_timer_start.tv_sec) * 1000000000;
    timer_nanoseconds += wall_clock_timer_end.tv_nsec - wall_clock_timer_start.tv_nsec;
    f_timer_nanoseconds = (double)timer_nanoseconds;

    /* conservatively compensate for how much clock_gettime is off by */
    clock_gettime_1_duration = cpu_cycles_timer_start - rdtsc_timestamp_before_wall_clock_timer_start;
    clock_gettime_2_duration = rdtsc_timestamp_after_wall_clock_timer_end - cpu_cycles_timer_end;
    if (clock_gettime_1_duration < clock_gettime_2_duration) {
        clock_gettime_lesser_duration = (float)clock_gettime_1_duration;
    } else {
        clock_gettime_lesser_duration = (float)clock_gettime_2_duration;
    }
    clock_gettime_lesser_duration /= (time_function__assumed_cpu_clock_speed * 0.001);
    f_timer_nanoseconds -= clock_gettime_lesser_duration;

    if (f_timer_nanoseconds < 1000) { /* 1 microsecond */
        /* estimate time based on cpu clock cycles */
        printf("\n   ~%.0f ns", cpu_cycles / (time_function__assumed_cpu_clock_speed * 0.001));
    } else if (f_timer_nanoseconds < 10000) { /* 10 microseconds */
        /* interpolate between real time and cpu cycle estimate */
        float real_time_weight = (float)(f_timer_nanoseconds / 1000); /* 10 is 100%, 1 is 0%, 2 is 50% */
        f_timer_scaled_by_denomination = (real_time_weight - 1) * real_time_weight;
        f_timer_scaled_by_denomination += (cpu_cycles / time_function__assumed_cpu_clock_speed);
        f_timer_scaled_by_denomination /= real_time_weight;
        printf("\n   ~%.2f us", f_timer_scaled_by_denomination);
    } else if (f_timer_nanoseconds < 100000000000) { /* 100 seconds */
        /* there's an unreachable bug where this block's printf doesn't show up in the terminal
           if the time we measured is too short. i don't know why. */
        timer_logarithm = (int32_t)Time_function__log10(f_timer_nanoseconds);
        timer_logarithm_1000 = timer_logarithm / 3;

        f_timer_scaled_by_denomination = (float)(f_timer_nanoseconds / time_function__pow_1000_lookup_table[timer_logarithm_1000]);
        timer_logarithm -= timer_logarithm_1000 * 3;
        /* accurate within 100 nanoseconds */
        printf("\n    %.*f %s", 2 - timer_logarithm, f_timer_scaled_by_denomination, time_function__time_denominations[timer_logarithm_1000]);
    } else {
        f_timer_scaled_by_denomination = f_timer_nanoseconds / 1000000000;
        printf("\n    %.0f s", f_timer_scaled_by_denomination);
    }

    return func_return_value;
}

#endif /* TIME_FUNCTION_IMPLEMENTATION */
