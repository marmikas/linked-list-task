CC = gcc
CFLAGS = -Wall -Wextra

main: main.c address_book.c
	$(CC) $(CFLAGS) $^ -o $@


main.o: main.c
	$(CC) $(CFLAGS) $^ -o $@

address_book.o: address_book.c
	$(CC) $(CFLAGS) $^ -o $@


clean: 
	rm -f main