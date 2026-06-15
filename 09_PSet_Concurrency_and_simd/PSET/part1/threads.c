// Implement your task 2 solution here
// gcc -lpthread threads.c -o threads

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

int colors[64][64*3];

void *paint(void *arg) {
    int workID = *((int *)arg);
    printf("Artist %d is painting\n", workID);
    for (int i = 0; i < 64*3; i++) {
        colors[workID][i] = rand() % 256;
    }
    return NULL;
}

void save() {
    FILE *fp;
    fp = fopen("vfork.ppm", "w+");
    fputs("P3\n", fp);
    fputs("64 64\n", fp);
    fputs("255\n", fp);
    for (int i = 0; i < 64; i++) {
        for (int j = 0; j < 64*3; j++) {
            fprintf(fp, "%d", colors[i][j]);
            fputs(" ", fp);
        }
        fputs("\n", fp);
    }
    fclose(fp);
}

int main(int argc, char **argv) {
    int numberOfArtists = 64;
    pthread_t threads[numberOfArtists];
    int work_ids[numberOfArtists];
    for (int i = 0; i < numberOfArtists; i++) {
        work_ids[i] = i;
        pthread_create(&threads[i], NULL, paint, &work_ids[i]);
    }
    for (int i = 0; i < numberOfArtists; i++) {
        pthread_join(threads[i], NULL);
    }
    save();
    return 0;
}