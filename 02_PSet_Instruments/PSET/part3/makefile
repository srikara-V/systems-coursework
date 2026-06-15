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

# Execute one test at a time in a separate process.
# This will allow your program to move forard, even if there is a segfault.
all: ./src/*.c ./test/driver.c
	$(CC) $(CFLAGS) ./src/dynamicstring.c ./test/driver.c -I$(INCLUDE) -o ./bin/driver
	./bin/driver 1 ;  	./bin/driver 2 ;  		./bin/driver 3 ;  	./bin/driver 4 ;  	./bin/driver 5 ;  	./bin/driver 6 ;  	./bin/driver 7 ;  	./bin/driver 8 ;  	./bin/driver 9 ;  	./bin/driver 10 ; 	./bin/driver 11 ; 	./bin/driver 12

# Execute all of the tests in the same process, one function after the other.
one: ./src/*.c ./test/driver.c
	$(CC) $(CFLAGS) ./src/dynamicstring.c ./test/driver.c -I$(INCLUDE) -o ./bin/driver
	./bin/driver 

# Removes the binary files automatically
clean:
	rm ./bin/driver
