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
# Any include directories
INCLUDE=./include


# Why run 6 times instead of looping?
# Each execution of the process will run a separate program.
# This can be useful if one test passes but another fails.
driver: ./src/*.c ./test/driver.c
	$(CC) $(CFLAGS) ./src/cpsc_string.c ./test/driver.c -I$(INCLUDE) -o ./bin/driver
	./bin/driver 1 ; ./bin/driver 2 ; ./bin/driver 3 ; ./bin/driver 4 ; ./bin/driver 5 ; ./bin/driver 6  \
	./bin/driver 7 ; ./bin/driver 8 ; ./bin/driver 9 ; ./bin/driver 10 ; ./bin/driver 11 ; ./bin/driver 12 \
	./bin/driver 13 ; ./bin/driver 14 ; ./bin/driver 15 ; ./bin/driver 16 ; ./bin/driver 17 ; 

# A target is the name preceeding the colon
# Following the color are the prerequisites needed
# before the following commands are executed.
unittest: ./src/*.c ./test/unittest.c
	$(CC) $(CFLAGS) ./src/cpsc_string.c ./test/unittest.c -I$(INCLUDE) -o ./bin/unittest
	./bin/unittest

# Removes the binary files automatically
clean:
	rm ./bin/driver
	rm ./bin/unittest
