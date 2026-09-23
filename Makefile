CC = gcc
CFLAGS = -Wall -Wextra
SRCS = main.c address_book.c interface.c
OBJS = $(SRCS:.c=.o)
TARGET = address_book

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean: 
	rm -f $(OBJS) $(TARGET)

