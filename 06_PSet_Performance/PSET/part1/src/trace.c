//
// Compile with: clang -lm ./src/trace.c -o ./bin/trace
//
// Run with: ./trace
//
// This program generates a trace file(s) that represents
// addresses that get put into a cache.
//
//
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include "binary.h"

// Toggle these values to generate different
// addresses
#define BITWIDTH 8	// Our architecture is an 8-bit architecture
#define ADDRESSES 1024	// We will generate 512 instructions
#define RANGE 256	// The range of these instructions is a value 0-32



// Generate a regular data access pattern
//
// params: 	size - How many addresses to generate
//		range - The range of addresses
void incrementTrace(int size, int range){
	FILE* fp = fopen("increment.txt","w");

	for(int i=0; i < size; i++){
		char* bin=intToBinaryString((i%range),BITWIDTH);
		fprintf(fp,"%s\n",bin);
		free(bin);
	}

	fclose(fp);
}

// Generaet a random data access pattern
void randomTrace(int size, int range){
	FILE* fp = fopen("random.txt","w");

	srand(time(NULL));

	for(int i=0; i < size; ++i){
		char* bin = intToBinaryString((rand()%range),BITWIDTH);
		fprintf(fp,"%s\n",bin);
		free(bin);
	}

	fclose(fp);
}

// Generaetes a single value, over and over again.
// This is the most basic trace file.
void singleTrace(int size, int value){
	FILE* fp = fopen("single.txt","w");

	srand(time(NULL));

	for(int i=0; i < size; ++i){
		char* bin = intToBinaryString(value,BITWIDTH);
		fprintf(fp,"%s\n",bin);
		free(bin);
	}

	fclose(fp);
}


// Generate a more realistic data access pattern
// This will generate addresses that may repeat over time
void realisticTrace(int size, int range){
	FILE* fp = fopen("realistic.txt","w");
	int repeats =10;

	srand(time(NULL));

	for(int i=0; i < size;){

		// Determine if we have a jump instruction
		int isJump = rand()%2;
		
		// This is a safe guard to ensure last instructions are not
		// a set of repeats. This somewhat accurately represents unique
		// code that would end a program.
		if(i > range-(repeats*3)) { isJump=0; }

		// If a jump does not occur, then just generate a random instruction
		// otherwise, generate a few instructions and repeat them all 
		// several times thus emulating a loop.
		if (isJump==0){
			char* bin = intToBinaryString((rand()%range),BITWIDTH);
			fprintf(fp,"%s\n",bin);
			free(bin);
			++i;
		}else{
				
			char* bin1 = intToBinaryString((rand()%range),BITWIDTH);
			char* bin2 = intToBinaryString((rand()%range),BITWIDTH);
			char* bin3 = intToBinaryString((rand()%range),BITWIDTH);
			
			for(int j = 0; j < repeats && i < size; j++, i+=3){
				fprintf(fp,"%s\n",bin1);
				fprintf(fp,"%s\n",bin2);
				fprintf(fp,"%s\n",bin3);
			}
			
			free(bin1);
			free(bin2);
			free(bin3);
		}
	}

	fclose(fp);
}

// Should have more misses than hits
void unfriendly_cache(int size, int range){
	FILE* fp = fopen("unfriendly_cache.txt","w");

	// TODO
	int A = 0;
	char *A_buf = intToBinaryString(A, BITWIDTH);
	int A_idx = binaryStringRangeToInt(A_buf, 1, 2);
	free(A_buf);

	int B = -1;
	for (int i = 1; i < size; i++) {
		char *i_buf = intToBinaryString(i, BITWIDTH);
		int i_idx = binaryStringRangeToInt(i_buf, 1, 2);
		if (i_idx == A_idx) {
			B = i;
			free(i_buf);
			break;
		}
		free(i_buf);
	}
	
	for (int i = 0; i < size; i++) {
		int num;
		if (i % 2 == 0) {
			num = A;
		} else {
			num = B;
		}
		char *num_buf = intToBinaryString(num, BITWIDTH);
		fprintf(fp, "%s\n", num_buf);
		free(num_buf);
	}
	fclose(fp);
}

// Should have more hits than misses
void friendly_cache(int size, int range){
	FILE* fp = fopen("friendly_cache.txt","w");

	// TODO
	int hot[4] = {0, 2, 4, 6};
	for (int i = 0; i < size; i++) {
		int x = hot[i % 4];
		char *x_buf = intToBinaryString(x, BITWIDTH);
		fprintf(fp, "%s\n", x_buf);
		free(x_buf);
	}
	fclose(fp);
}


int main(){

	// Functions that generate / simulate some memory address accesses
	incrementTrace(ADDRESSES,RANGE); 
	randomTrace(ADDRESSES,RANGE);
	realisticTrace(ADDRESSES,RANGE);
	singleTrace(ADDRESSES,42);
	friendly_cache(ADDRESSES,RANGE);
	unfriendly_cache(ADDRESSES,RANGE);

/*
	// Some unit tests for the binary conversions if you want
	// to play around with larger cache sets and sizes
	char* test1 = intToBinaryString(255,BITWIDTH);
	printf("Example: 255 = %s\n", test1);
	printf("Binary(0,0) of 255: %d\n",binaryStringRangeToInt(test1, 0, 0));
	printf("Binary(0,1) of 255: %d\n",binaryStringRangeToInt(test1, 0, 1));
	printf("Binary(0,2) of 255: %d\n",binaryStringRangeToInt(test1, 0, 2));
	printf("Binary(0,3) of 255: %d\n",binaryStringRangeToInt(test1, 0, 3));
	printf("Binary(0,4) of 255: %d\n",binaryStringRangeToInt(test1, 0, 4));
	printf("Binary(0,5) of 255: %d\n",binaryStringRangeToInt(test1, 0, 5));
	printf("Binary(0,6) of 255: %d\n",binaryStringRangeToInt(test1, 0, 6));
	printf("Binary(0,7) of 255: %d\n",binaryStringRangeToInt(test1, 0, 7));
	free(test1);


	char* test2 = intToBinaryString(0,BITWIDTH);
	printf("\nExample: 0 = %s\n", test2);
	printf("Binary(0,0) of 0: %d\n",binaryStringRangeToInt(test2, 0, 0));
	printf("Binary(1,1) of 0: %d\n",binaryStringRangeToInt(test2, 1, 1));
	printf("Binary(2,2) of 0: %d\n",binaryStringRangeToInt(test2, 2, 2));
	printf("Binary(3,3) of 0: %d\n",binaryStringRangeToInt(test2, 3, 3));
	printf("Binary(4,4) of 0: %d\n",binaryStringRangeToInt(test2, 4, 4));
	printf("Binary(5,5) of 0: %d\n",binaryStringRangeToInt(test2, 5, 5));
	printf("Binary(6,6) of 0: %d\n",binaryStringRangeToInt(test2, 6, 6));
	printf("Binary(7,7) of 0: %d\n",binaryStringRangeToInt(test2, 7, 7));
	free(test2);

	char* test3 = intToBinaryString(42,BITWIDTH);
	printf("\nExample: 42 = %s\n", test3);
	printf("Binary(0,0) of 42: %d\n",binaryStringRangeToInt(test3, 0, 0));
	printf("Binary(1,1) of 42: %d\n",binaryStringRangeToInt(test3, 1, 1));
	printf("Binary(2,2) of 42: %d\n",binaryStringRangeToInt(test3, 2, 2));
	printf("Binary(3,3) of 42: %d\n",binaryStringRangeToInt(test3, 3, 3));
	printf("Binary(4,4) of 42: %d\n",binaryStringRangeToInt(test3, 4, 4));
	printf("Binary(5,5) of 42: %d\n",binaryStringRangeToInt(test3, 5, 5));
	printf("Binary(6,6) of 42: %d\n",binaryStringRangeToInt(test3, 6, 6));
	printf("Binary(7,7) of 42: %d\n",binaryStringRangeToInt(test3, 7, 7));
	free(test3);
	

	char* test4 = intToBinaryString(81,BITWIDTH);
	printf("\nExample: 81 = %s\n", test4);
	printf("Binary(0,0) of 81: %d\n",binaryStringRangeToInt(test4, 0, 0));
	printf("Binary(0,1) of 81: %d\n",binaryStringRangeToInt(test4, 0, 1));
	printf("Binary(1,1) of 81: %d\n",binaryStringRangeToInt(test4, 1, 1));
	printf("Binary(1,2) of 81: %d\n",binaryStringRangeToInt(test4, 1, 2));
	printf("Binary(1,3) of 81: %d\n",binaryStringRangeToInt(test4, 1, 3));
	printf("Binary(2,5) of 81: %d\n",binaryStringRangeToInt(test4, 2, 5));
	printf("Binary(5,7) of 81: %d\n",binaryStringRangeToInt(test4, 5, 7));
	printf("Binary(6,7) of 81: %d\n",binaryStringRangeToInt(test4, 6, 7));
	printf("Binary(7,7) of 81: %d\n",binaryStringRangeToInt(test4, 7, 7));
	free(test4);
*/
	return 0;
}
