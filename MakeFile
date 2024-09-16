CC = gcc
CFLAGS = -Wall

all: hw3 minmax gendata

hw3: hw3.o
	$(CC) $(CFLAGS) -o hw3 hw3.o

minmax: minmax.o
	$(CC) $(CFLAGS) -o minmax minmax.o

gendata: gendata.o
	$(CC) $(CFLAGS) -o gendata gendata.o

hw3.o: hw3.c
	$(CC) $(CFLAGS) -c hw3.c

minmax.o: minmax.c
	$(CC) $(CFLAGS) -c minmax.c

gendata.o: gendata.c
	$(CC) $(CFLAGS) -c gendata.c

clean:
	rm -f *.o hw3 minmax gendata
