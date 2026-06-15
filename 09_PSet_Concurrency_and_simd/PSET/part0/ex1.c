// For this exercise, you are going to read in data from a file called 'data.txt'
// Increment all of the values by 1 and print them to the stdout on the terminal.
// 
// You will compile this source using the following:
// clang -std=c11 -mavx2 ex1.c -o ./bin/ex1prog
//
// Run as normal with: 
// ./bin/ex1prog
//
#include <stdio.h>
#include <immintrin.h>

// print (Note, you may need to change this function or write another for your data)
void print__m256(__m256 data){
	float*f = (float*)&data;
	printf("%f %f %f %f %f %f %f %f\n", f[0],f[1],f[2],f[3],f[4],f[5],f[6],f[7]);
}

void print__m256i(__m256i data) {
	int *i = (int *) &data;
	printf("%d %d %d %d %d %d %d %d\n", i[0], i[1], i[2], i[3], i[4], i[5], i[6], i[7]);
}

int main(){

	FILE *file = fopen("data.txt", "r");
	if (file == NULL) {
		printf("Error opening file\n");
		return 1;
	}
	int data[1024];
	int n = 0;
	while (n < 1024 && fscanf(file, "%d", &data[n]) == 1) {
		n++;
	}
	fclose(file);

	__m256i one = _mm256_set1_epi32(1);
	for (int i = 0; i <= n - 8; i += 8) {
		__m256i chunk = _mm256_loadu_si256((__m256i *) &data[i]);
		__m256i incremented = _mm256_add_epi32(chunk, one);
		print__m256i(incremented);
	}

	return 0;
}
