#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int __NUM_EXECUTED_FUNCTIONS__ = 0;
int __INIT_FLAG__ = 0;
clock_t __PROG_START_TIME__;
clock_t __PROG_END_TIME__;
void *__MAIN_ADDR__;

__attribute__((no_instrument_function))
void __cyg_profile_func_enter(void *this_fn, void *call_site){
	if (!__INIT_FLAG__){
		__INIT_FLAG__ = 1;
		__PROG_START_TIME__ = clock();
		__MAIN_ADDR__ = this_fn;
	}
	printf("Function entered %p from %p\n", this_fn, call_site);
	__NUM_EXECUTED_FUNCTIONS__++;
}

__attribute__((no_instrument_function))
void __cyg_profile_func_exit(void *this_fn, void *call_site){
	printf("Function %p exited from %p\n", this_fn, call_site);
	if (this_fn == __MAIN_ADDR__){
		printf("Total Functions called=%d\n", __NUM_EXECUTED_FUNCTIONS__);
		__PROG_END_TIME__ = clock();
		printf("Total Execution Time=%.4f seconds\n", ((double)(__PROG_END_TIME__ - __PROG_START_TIME__))/CLOCKS_PER_SEC);
	}
}

