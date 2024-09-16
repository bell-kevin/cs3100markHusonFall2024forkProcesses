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

    // Create pipes for communication
    int pipe_fd[2];
    if (pipe(pipe_fd) == -1) {
        perror("Pipe failed");
        exit(1);
    }

    for (i = 0; i < numForks; i++) {
        pid = fork();
        if (pid < 0) {
            perror("Fork failed");
            exit(1);
        } else if (pid == 0) {
            // Child process
            close(pipe_fd[0]); // Close reading end of the pipe

            // Execute the minmax program
            int min, max; // Variables to hold min and max values
            const char *args[] = {"minmax", fileName, NULL};
            execv("./minmax", (char *const *)args);
            perror("Exec failed");
            exit(1);
        }
    }

    // Parent process
    close(pipe_fd[1]); // Close writing end of the pipe

    // Parent process waits for all children
    for (i = 0; i < numForks; i++) {
        int status;
        pid_t child_pid = wait(&status);
        if (WIFEXITED(status)) {
            // Read min and max values from the pipe
            int min, max;
            read(pipe_fd[0], &min, sizeof(min));
            read(pipe_fd[0], &max, sizeof(max));

            // Print child process info
            printf("child #: %d | pid: %d | min: %d | max: %d | Wall(sec): %f | CPU(sec): %f\n",
                   i, child_pid, min, max, 0.0, 0.0); // Replace 0.0 with actual timing values if needed
        }
    }

    clock_t end_time = clock();
    double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    printf("Time taken by parent process: %f seconds\n", time_taken);
    return 0;
}
