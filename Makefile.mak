# Makefile for hw3 and minmax programs

# Compiler to use
CC = gcc

# Compiler flags
CFLAGS = -Wall -Wextra -pedantic

# Executable names
EXEC_HW3 = hw3
EXEC_MINMAX = minmax

# Source files
SRC_HW3 = hw3.c
SRC_MINMAX = minmax.c

# Default target
all: $(EXEC_HW3) $(EXEC_MINMAX)

# Rule to build hw3
$(EXEC_HW3): $(SRC_HW3)
	$(CC) $(CFLAGS) -o $(EXEC_HW3) $(SRC_HW3)

# Rule to build minmax
$(EXEC_MINMAX): $(SRC_MINMAX)
	$(CC) $(CFLAGS) -o $(EXEC_MINMAX) $(SRC_MINMAX)

# Clean up the directory by removing executables
clean:
	rm -f $(EXEC_HW3) $(EXEC_MINMAX)

# Phony targets
.PHONY: all clean
