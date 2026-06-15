# Welcome to a 'makefile'
# I have added some comments to help you understand what is going on.
# 'makefile' is otherwise the typical name for a file that includes 'make rules'.
# If you do not specify a particular target (e.g. make test), then the first
# rule will execute by default.
#
#
# The compiler that we will be using
CC=g++
# Any C program flags
CFLAGS=-O2

# Execute one test at a time in a separate process.
# This will allow your program to move forard, even if there is a segfault.
all: ./src/dataaccess_aos.cpp ./src/dataaccess_soa.cpp
	$(CC) $(CFLAGS) ./src/dataaccess_aos.cpp -o ./bin/aos
	$(CC) $(CFLAGS) ./src/dataaccess_soa.cpp -o ./bin/soa 

run:
	./bin/aos
	./bin/soa

# Removes the binary files automatically
clean:
	rm ./bin/soa ./bin/aos
