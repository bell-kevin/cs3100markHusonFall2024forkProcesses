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
            int min, max; // Variables to hold min and max values
            const char *args[] = {"minmax", fileName, NULL};
            execv("./minmax", (char *const *)args);
            perror("Exec failed");
            exit(1);
        }
    }

    // Parent process waits for all children
    for (i = 0; i < numForks; i++) {
        int status;
        pid_t child_pid = wait(&status);
        if (WIFEXITED(status)) {
            // Assuming minmax returns min and max through exit status
            // You may need to adjust this part based on how minmax outputs results
            // For example, if minmax prints results to stdout, you might need to capture that output
            // Here we just print the child process info
            printf("child #: %d | pid: %d | min: %d | max: %d | Wall(sec): %f | CPU(sec): %f\n",
                   i, child_pid, min, max, 0.0, 0.0); // Replace 0.0 with actual timing values if needed
        }
    }

    clock_t end_time = clock();
    double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    printf("Time taken by parent process: %f seconds\n", time_taken);
    return 0;
}
