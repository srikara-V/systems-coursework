# Commented lines that are ignored starte with the '#' mark.
# A helpful tutorial for more information on make
# https://www.cs.swarthmore.edu/~newhall/unixhelp/howto_makefiles.html

all: avx1.c avx2.c avx3.c avx4.c avx5.c ex1.c ex2.c 
	clang -std=c11 -mavx2 avx1.c -o ./bin/avx1prog
	clang -std=c11 -mavx2 avx2.c -o ./bin/avx2prog
	clang -std=c11 -mavx2 avx3.c -o ./bin/avx3prog
	clang -std=c11 -mavx2 avx4.c -o ./bin/avx4prog
	clang -std=c11 -mavx2 avx5.c -o ./bin/avx5prog
	clang -std=c11 -mavx2 ex1.c -o ./bin/ex1prog
	clang -std=c11 -mavx2 ex2.c -o ./bin/ex2prog

run:
	./bin/avx1prog
	./bin/avx2prog
	./bin/avx3prog
	./bin/avx4prog
	./bin/avx5prog
	./bin/ex1prog
	./bin/ex2prog

clean :
	rm ./bin/avx1prog ./bin/avx2prog ./bin/avx3prog ./bin/avx4prog ./bin/avx5prog ./bin/ex1prog ./bin/ex2prog
