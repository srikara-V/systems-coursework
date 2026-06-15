# Commented lines that are ignored starte with the '#' mark.
# A helpful tutorial for more information on make
# https://www.cs.swarthmore.edu/~newhall/unixhelp/howto_makefiles.html

cbuild: ./src/painters.c 
	gcc -std=c11 ./src/painters.c -o ./bin/prog -lpthread

run:
	./bin/prog

clean :
	rm ./bin/prog canvas.ppm
