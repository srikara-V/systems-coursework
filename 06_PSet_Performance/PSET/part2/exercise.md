# Exercise.md

Run `make` and then `make run` to observe the performance of the two programs.

1. Which of 'array of structures' (aos) or 'structure of arrays' (soa) did you find performed better?

The structure of arrays performed better than the array of structures.

2. Try running a profiler like perf in your linux environment with the following:
	- `perf stat --repeat 10 -e cycles,instructions,cache-references,cache-misses,faults  ./bin/soa`
	- `perf stat --repeat 10 -e cycles,instructions,cache-references,cache-misses,faults  ./bin/aos`
	- Write **two** observations that may otherwise explain the performance (I will include a sample below in case you cannot run perf).

SoA executes ~1.07 million instructions, and AoS executes ~1.82 million instructions, which is almost double. Also, SoA had 1,821 cashe misses while AoS had 2,623 cache misses (AoS also has almost double the cache references overall, so it pulls more data per access).

3. Why in both cases does it appear that both benchmarks generally get faster?

Both benchmarks get faster over time because after the first run, the program’s data remains in the CPU caches, and this reduces the number of times the program accesses from the main memory.



Sample output from perf

```
mike@system76-pc:~/monorepo-template/05_PSet_Performance/PSET/part2$ perf stat --repeat 10 -e cycles,instructions,cache-references,cache-misses,faults  ./bin/soa;
Elapsed time in nanoseconds SoA: 163054 ns
Elapsed time in nanoseconds SoA: 143627 ns
Elapsed time in nanoseconds SoA: 158839 ns
Elapsed time in nanoseconds SoA: 238759 ns
Elapsed time in nanoseconds SoA: 201015 ns
Elapsed time in nanoseconds SoA: 215709 ns
Elapsed time in nanoseconds SoA: 177786 ns
Elapsed time in nanoseconds SoA: 284978 ns
Elapsed time in nanoseconds SoA: 160452 ns
Elapsed time in nanoseconds SoA: 165785 ns

 Performance counter stats for './bin/soa' (10 runs):

           837,944      cpu_atom/cycles:u/                                                      ( +- 27.70% )
     <not counted>      cpu_core/cycles:u/                                                      ( +- 28.62% )  (0.00%)
         1,074,791      cpu_atom/instructions:u/         #    1.28  insn per cycle              ( +- 28.06% )
     <not counted>      cpu_core/instructions:u/                                                ( +- 33.04% )  (0.00%)
            10,359      cpu_atom/cache-references:u/                                            ( +- 27.46% )
     <not counted>      cpu_core/cache-references:u/                                            ( +- 28.53% )  (0.00%)
             1,821      cpu_atom/cache-misses:u/         #   17.58% of all cache refs           ( +- 38.88% )
     <not counted>      cpu_core/cache-misses:u/                                                ( +- 34.12% )  (0.00%)
               172      faults:u                                                                ( +-  0.17% )

          0.003365 +- 0.000173 seconds time elapsed  ( +-  5.13% )

mike@system76-pc:~/monorepo-template/05_PSet_Performance/PSET/part2$ perf stat --repeat 10 -e cycles,instructions,cache-references,cache-misses,faults  ./bin/aos 
Elapsed time in nanoseconds AoS: 204674 ns
Elapsed time in nanoseconds AoS: 208576 ns
Elapsed time in nanoseconds AoS: 218241 ns
Elapsed time in nanoseconds AoS: 155829 ns
Elapsed time in nanoseconds AoS: 161621 ns
Elapsed time in nanoseconds AoS: 154106 ns
Elapsed time in nanoseconds AoS: 140398 ns
Elapsed time in nanoseconds AoS: 157964 ns
Elapsed time in nanoseconds AoS: 152267 ns
Elapsed time in nanoseconds AoS: 167028 ns

 Performance counter stats for './bin/aos' (10 runs):

     <not counted>      cpu_atom/cycles:u/                                                      (0.00%)
         1,109,581      cpu_core/cycles:u/                                                      ( +-  1.03% )
     <not counted>      cpu_atom/instructions:u/                                                (0.00%)
         1,822,772      cpu_core/instructions:u/         #    1.64  insn per cycle              ( +-  0.00% )
     <not counted>      cpu_atom/cache-references:u/                                            (0.00%)
            20,236      cpu_core/cache-references:u/                                            ( +-  0.84% )
     <not counted>      cpu_atom/cache-misses:u/                                                (0.00%)
             2,623      cpu_core/cache-misses:u/         #   12.96% of all cache refs           ( +- 31.14% )
               196      faults:u                                                                ( +-  0.17% )

          0.002200 +- 0.000119 seconds time elapsed  ( +-  5.41% )

mike@system76-pc:~/monorepo-template/05_PSet_Performance/PSET/part2$ 
```
