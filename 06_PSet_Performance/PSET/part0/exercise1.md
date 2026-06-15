1. What is Moore's Law?

It states that generally, the number of transistors were roughly doubling every 18 months (allowing clock speed to increase). 

2. What is Dennard Scaling?

Dennard scaling states that as transistors on chips shrink, their power density remains constant, which allows the increase of transitors on chips without an overall rise in heat, but this ran out in the 2000s where we can no longer dissapate the heat off the chips fast enough to make them run faster.

3. Do a little more research and discuss how microprocessor manufacturer's (Intel, AMD, etc.) are trying to increase the performance of our machines due to Dennard Scaling.

Microprocessor manufacturers are trying to increase the performance by have multi-core processors (adding more cores instead of making one core faster) and instruction-level parallelism (where CPUs execute multiple instructions simultaenously within a single core).

4. In the video, why does Professor Berger run the experiment 30 times? Why not once? Why not 3000?

If he ran it once, he wouldn't be able to account for the varience (because programs can run at different speeds at different times). It is not worth running the experiment 3000 times because standard error = sigma / sqrt(n), where sigma is variance and n is the number of times you run, so improvements with an increase in number of times you run it diminishes. Thus, going from 30 to 3000 improves confidence by about 10x but costs 100x more time, so it's not worth it.

5. When running an experiment on our machines, what factors do you think can effect the performance of a program each time we run it? That is, why might we get some variance in a programs overall run-time?

One factor could be the cache state (sometimes, you would have more cache hits and other times you may have more cache misses). Or, a previous program could affect the branch predictor. Also, there is variance introduced with any context-switching.

6. What is Causal Profiling? (Searching for the tool 'Coz' may help your results)

Causal profiling tells you how much your program would speed up if you optimized a specific function or thing in the program.
