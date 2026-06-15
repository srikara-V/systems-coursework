# Welcome to a 'makefile'
# I have added some comments to help you understand what is going on.
# 'makefile' is otherwise the typical name for a file that includes 'make rules'.
# If you do not specify a particular target (e.g. make test), then the first
# rule will execute by default.
#
#
# The compiler that we will be using
CC=gcc
# Any C program flags
CFLAGS=-g -Wall -Werror
# Any C program flags
LDLIBS=-lm
# Any include directories
INCLUDE=./include

# Execute one test at a time in a separate process.
# This will allow your program to move forard, even if there is a segfault.
all: ./src/trace.c ./src/simulator.c
	$(CC) $(CFLAGS) ./src/trace.c -I$(INCLUDE) -o ./bin/trace $(LDLIBS)
	$(CC) $(CFLAGS) ./src/simulator.c -I$(INCLUDE) -o ./bin/simulator $(LDLIBS)

run:
	./bin/trace
	./bin/simulator realistic.txt all 
	./bin/simulator single.txt all 
	./bin/simulator random.txt all 
	./bin/simulator increment.txt all 
	./bin/simulator unfriendly_cache.txt all 
	./bin/simulator friendly_cache.txt all 


# Removes the binary files automatically
clean:
	rm ./bin/trace ./bin/simulator friendly_cache.txt random.txt realistic.txt single.txt unfriendly_cache.txt increment.txt
