# William Bailey 1387068
CC     = gcc
CFLAGS = -Wall -Wextra -g

inventory: main.o inventory.o
	$(CC) main.o inventory.o -o inventory

main.o: main.c inventory.h
	$(CC) $(CFLAGS) -c main.c

inventory.o: inventory.c inventory.h
	$(CC) $(CFLAGS) -c inventory.c

clean:
	rm -rf inventory *.o inventory.dSYM