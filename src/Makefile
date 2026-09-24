CFLAGS = -Wall -Wextra 
SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)
TARGET = address_book
LDFLAGS = -L../lib -laddrbook -Wl,-rpath,'$$ORIGIN/../lib'

BINDIR = /usr/local/bin

.PHONY: all clean install uninstall

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET) $(LDFLAGS) 

%.o: %.c
	$(CC) $(CFLAGS) -I../lib -c $< -o $@


install: all
	install -d $(BINDIR)
	install -m 755 $(TARGET) $(BINDIR)/

uninstall:
	rm -f $(BINDIR)/$(TARGET)


clean: 
	rm -f $(OBJS) $(TARGET)

