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
all: ./tool.c
	$(CC) $(CFLAGS) ./tool.c -I$(INCLUDE) -o ./bin/driver
	./bin/driver barebones.s

run:
	./bin/driver barebones.s


# Removes the binary files automatically
clean:
	rm ./bin/driver
