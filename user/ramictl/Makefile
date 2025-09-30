
CC=gcc
CFLAGS=-Wall
LDFLAGS=-lcrypto

all: ramictl rami_daemon

ramictl: main.o cli_interface.o config_parser.o
	$(CC) $(CFLAGS) main.o cli_interface.o config_parser.o ../../core/allocator/rami_alloc.o ../../core/lib/dedup.o -o ramictl $(LDFLAGS)

rami_daemon: rami_daemon.o config_parser.o
	$(CC) $(CFLAGS) rami_daemon.o config_parser.o ../../core/allocator/rami_alloc.o ../../core/lib/dedup.o -o rami_daemon $(LDFLAGS)

main.o: main.c
	$(CC) $(CFLAGS) -c main.c

cli_interface.o: cli_interface.c
	$(CC) $(CFLAGS) -c cli_interface.c

config_parser.o: config_parser.c
	$(CC) $(CFLAGS) -c config_parser.c

rami_daemon.o: rami_daemon.c
	$(CC) $(CFLAGS) -c rami_daemon.c

clean:
	rm -f *.o ramictl rami_daemon
