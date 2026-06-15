# Default compiler
CC=gcc
# Any default flags
CFLAGS=-g
# Any include directories
INCLUDE=

TESTNAMEFILES=test1 test2 test3 test4 test5 test6 test7 test8 test9 test10

call:
	make cbuild
	make linkallc
	make run_our_allocator

dall:
	make dbuild
	make linkalld
	make run_our_allocator

dbuild: ./d/*.d
	dmd $(CFLAGS) -c ./d/*.d -of=./bin/mymalloc.o

# You may use C or C++ and modify this build rule if you use C++
cbuild: 
	clang $(CFLAGS) -c ./c/mymalloc.c -o ./bin/mymalloc.o

# link all of our tests and our library.
# I am using a bash 'for loop' to build each of the tests, and then
# link the test with our custom allocator (an object file)
linkallc: 
	for i in $(TESTNAMEFILES); do \
		clang -g -I./c/ ./bin/mymalloc.o -o ./bin/$${i}_mymalloc ./tests/$${i}.c; \
    done

linkalld:
	for i in $(TESTNAMEFILES); do \
		clang -g -I./c/ ./bin/mymalloc.o -o ./bin/$${i}_mymalloc ./tests/$${i}.c -lphobos2; \
	done

# Run all of the tests with our allocator
run_our_allocator:
	for i in $(TESTNAMEFILES); do \
		./bin/$${i}_mymalloc; \
	done

# Useful test to see how many allocations have taken place using valgrind with our
# c based malloc allocator.
valgrind_allocations:
	for i in $(TESTNAMEFILES); do \
		valgrind ./bin/$${i}_mymalloc; \
	done

# Removes the binary files automatically
clean:
	rm ./bin/mymalloc.o 
	for i in $(TESTNAMEFILES); do \
		rm ./bin/$${i}_mymalloc; \
	done 
