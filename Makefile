CC     = gcc
CFLAGS = -Wall -Wextra -Werror -g

inventory: main.o inventory.o
	$(CC) main.o inventory.o -o inventory

main.o: main.c inventory.h
	$(CC) $(CFLAGS) -c main.c

inventory: inventory.c inventory.h
	$(CC) $(CFLAGS) -c inventory.c

.PHONY: clean

clean: 
	rm -rf inventory *.o inventory.dSYM
