#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BIAS 0

int main(int argc, char *argv[]) {
    const char *filename;
    FILE *ft;
    int numtogen = 1000000;
    int randomnum, i;

    if (argc < 2) {
        printf("Usage: gendata <filename> [number of numbers]\n");
        return 1;
    }
    if (argc == 3) {
        numtogen = atoi(argv[2]);
    }

    filename = argv[1];
    srand(time(NULL));
    ft = fopen(filename, "wb");
    if (ft) {
        for (i = 0; i < numtogen; i++) {
            randomnum = rand() % numtogen + BIAS;
            fwrite(&randomnum, sizeof(int), 1, ft);
        }
        fclose(ft);
    }
    return 0;
}
