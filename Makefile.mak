# Compiler
CC = gcc

# Compiler flags
CFLAGS = -Wall

# Targets
TARGETS = hw3 minmax gendata

# Default target
all: $(TARGETS)

# Rule to create hw3 executable
hw3: hw3.o
	$(CC) $(CFLAGS) -o hw3 hw3.o

# Rule to create minmax executable
minmax: minmax.o
	$(CC) $(CFLAGS) -o minmax minmax.o

# Rule to create gendata executable
gendata: gendata.o
	$(CC) $(CFLAGS) -o gendata gendata.o

# Rule to compile hw3.o
hw3.o: hw3.c
	$(CC) $(CFLAGS) -c hw3.c

# Rule to compile minmax.o
minmax.o: minmax.c
	$(CC) $(CFLAGS) -c minmax.c

# Rule to compile gendata.o
gendata.o: gendata.c
	$(CC) $(CFLAGS) -c gendata.c

# Clean target to remove object files and executables
clean:
	rm -f *.o $(TARGETS)

# Phony targets
.PHONY: all clean
