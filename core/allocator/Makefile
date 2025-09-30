
CC=gcc
CFLAGS=-c -Wall

all: rami_alloc.o

rami_alloc.o: rami_alloc.c rami_alloc.h
	$(CC) $(CFLAGS) rami_alloc.c

clean:
	rm -f *.o
