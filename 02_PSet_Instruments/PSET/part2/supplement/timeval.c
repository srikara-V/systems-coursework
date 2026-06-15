// Author: Michael D. Shah
// Created: 10/2/19
// Last Updated: 8/31/25
// Please do not redistrubte without asking
// Please learn from this example however!
//
// gcc timeval.c -o prog && ./prog
//
// Find more help under 'man gettimeofday'
//
#include <stdio.h>      // I/O functions
#include <sys/time.h>   // Contains struct for timeval
#include <unistd.h>     // For the 'sleep' command

#define DEBUG 1
#define SLEEPTIME 5

int main ()
{
    // Create two clocks that will record the time.
    struct timeval start;
    struct timeval end;
    // Get the starting time
    gettimeofday(&start,NULL);
    // Put our program to sleep for 'SLEEPTIME' seconds
#if DEBUG
    sleep(SLEEPTIME);
#endif
    // Get the time at this point (i.e. roughly 5 seconds later)
    gettimeofday(&end,NULL);

    // Now compute the difference
    long seconds        = (end.tv_sec - start.tv_sec);
    long microseconds   = (seconds*1'000'000L + end.tv_usec) - start.tv_usec;

    printf ("\t%ld seconds elapsed\n", seconds);
    printf ("\tor more accurately %ld microseconds elapsed\n", microseconds);

    // The value as a double is produced as follows
    double secondsDecimal = (double)microseconds / 1'000'000.0;
    printf ("\twhich is %lf seconds elapsed\n", secondsDecimal);

    return 0;
}
