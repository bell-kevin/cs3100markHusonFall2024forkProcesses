#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: minmax <file name>\n");
        return 1;
    }

    const char *fileName = argv[1];
    FILE *file = fopen(fileName, "rb");
    if (!file) {
        perror("File opening failed");
        return 1;
    }

    int num, min, max;
    fread(&num, sizeof(int), 1, file);
    min = max = num;

    while (fread(&num, sizeof(int), 1, file) == 1) {
        if (num < min) min = num;
        if (num > max) max = num;
    }

    fclose(file);
    printf("Min: %d, Max: %d\n", min, max);
    return 0;
}
