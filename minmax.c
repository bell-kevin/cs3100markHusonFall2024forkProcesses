#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: minmax <file name>\n");
        return 1;
    }

    const char *fileName = argv[1];
    FILE *file = fopen(fileName, "rb");
    if (!file) {
        perror("Failed to open file");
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

    // Write min and max to stdout (which will be read by the parent process)
    write(STDOUT_FILENO, &min, sizeof(min));
    write(STDOUT_FILENO, &max, sizeof(max));

    return 0;
}
