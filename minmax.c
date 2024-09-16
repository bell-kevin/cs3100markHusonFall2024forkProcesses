#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <time.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: minmax <fork number> <file name>\n");
        return 1;
    }

    int fork_num = atoi(argv[1]);
    const char *fileName = argv[2];

    FILE *ft = fopen(fileName, "rb");
    if (!ft) {
        perror("File opening failed");
        return 1;
    }

    int num, min = __INT_MAX__, max = __INT_MIN__;
    clock_t start_time = clock();
    struct rusage usage_start, usage_end;

    while (fread(&num, sizeof(int), 1, ft) == 1) {
        if (num < min) min = num;
        if (num > max) max = num;
    }

    fclose(ft);

    clock_t end_time = clock();
    double wall_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;

    // Get CPU time used by the child process
    getrusage(RUSAGE_SELF, &usage_end);
    double cpu_time = (double)(usage_end.ru_utime.tv_sec + usage_end.ru_utime.tv_usec / 1e6) -
                      (double)(usage_start.ru_utime.tv_sec + usage_start.ru_utime.tv_usec / 1e6);

    printf("child #: %d | pid: %d | min: %d | max: %d | Wall(sec): %f | CPU(sec): %f\n",
           fork_num, getpid(), min, max, wall_time, cpu_time);

    return 0;
}
