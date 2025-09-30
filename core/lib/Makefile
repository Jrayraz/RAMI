
CC=gcc
CFLAGS=-I/usr/include/openssl -c -Wall

all: dedup.o

dedup.o: dedup.c dedup.h
	$(CC) $(CFLAGS) dedup.c

clean:
	rm -f *.o
