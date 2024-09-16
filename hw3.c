#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <sys/resource.h>

void print_usage() {
    printf("Usage: hw3 <number of forks> <file name to read>\n");
}

int main(int argc, char *argv[]) {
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

    // Print your name
    printf("My name is: Kevin Bell\n");

    int pipefd[2];
    if (pipe(pipefd) == -1) {
        perror("pipe");
        return 1;
    }

    clock_t start_time = clock();
    struct rusage usage_start, usage_end;

    for (int i = 0; i < numForks; i++) {
        pid_t pid = fork();
        if (pid == 0) {
            // Child process
            close(pipefd[0]); // Close read end
            char arg[10];
            sprintf(arg, "%d", i); // Pass the fork number as an argument
            char *args[] = {"./minmax", arg, fileName, NULL};
            execv(args[0], args);
            perror("execv failed");
            exit(1);
        } else if (pid < 0) {
            perror("fork");
            return 1;
        }
    }

    // Parent process
    close(pipefd[1]); // Close write end

    for (int i = 0; i < numForks; i++) {
        wait(NULL); // Wait for all child processes
    }

    clock_t end_time = clock();
    double wall_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;

    // Get CPU time used by the parent process
    getrusage(RUSAGE_SELF, &usage_end);
    double cpu_time = (double)(usage_end.ru_utime.tv_sec + usage_end.ru_utime.tv_usec / 1e6) -
                      (double)(usage_start.ru_utime.tv_sec + usage_start.ru_utime.tv_usec / 1e6);

    printf("Wall clock time %f seconds, main CPU time %f.\n", wall_time, cpu_time);

    return 0;
}
