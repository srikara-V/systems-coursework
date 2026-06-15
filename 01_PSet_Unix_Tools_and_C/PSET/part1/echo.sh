#!/bin/sh

# This is a shell script. '#' signs are comments
# You can run this shell script the following way:
# 1. sh echo.sh 
# 2. chmod u+x and then ./echo.sh
#    ^ This makes the shell script executable for the
#      current user (i.e. you!)

# Empty input test
echo
./myecho
echo

# One argument
echo hello
./myecho hello
echo

# Multiple arguments
echo     1 2 3
./myecho 1 2 3
echo

# mixed arguments
echo     1 2 3 "Hello Terminal World"
./myecho 1 2 3 "Hello Terminal World"
echo

# Composability with other unix commands/programs
# 'sed' is a neat program for transforming text.
# Do not worry if you have not mastered 'sed' syntax,
# this is primarily an example.
echo "hheelloo ssyysstteemmss" | sed 's/\(.\)\1\+/\1/g'
./myecho "hheelloo ssyysstteemmss" | sed 's/\(.\)\1\+/\1/g'
echo
