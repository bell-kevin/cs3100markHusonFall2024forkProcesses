#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>

void print_usage() {
    printf("Usage: hw3 <number of forks> <file name to read>\n");
}

int main(int argc, char *argv[]) {
    // Print name
    printf("Program by: Kevin Bell\n\n");

    if (argc != 3) {
        print_usage();
        return 1;
    }

    int numForks = atoi(argv[1]);
    const char *fileName = argv[2];

    if (numForks < 1 || numForks > 4) {
        print_usage();
        return 1;
    }

    pid_t pid;
    int i;
    clock_t start_time = clock();

    for (i = 0; i < numForks; i++) {
        pid = fork();
        if (pid < 0) {
            perror("Fork failed");
            exit(1);
        } else if (pid == 0) {
            // Child process
            const char *args[] = {"minmax", fileName, NULL};
            execv("./minmax", (char *const *)args);
            perror("Exec failed");
            exit(1);
        }
    }

    // Parent process waits for all children
    for (i = 0; i < numForks; i++) {
        wait(NULL);
    }

    clock_t end_time = clock();
    double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    printf("Time taken by parent process: %f seconds\n", time_taken);
    return 0;
}
