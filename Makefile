CC = gcc
CFLAGS = -Wall -Wextra

address_book: main.c address_book.c interface.c
	$(CC) $(CFLAGS) $^ -o $@

main.o: main.c 
	$(CC) $(CFLAGS) $^ -o $@

address_book.o: address_book.c address_book.h
	$(CC) $(CFLAGS) $^ -o $@

interface.o: interface.c interface.h
	$(CC) $(CFLAGS) $^ -o $@


clean: 
	rm -f address_book