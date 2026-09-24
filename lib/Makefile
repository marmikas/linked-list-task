CFLAGS = -Wall -Wextra 
SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)
TARGET = libaddrbook.so
HEADERS = $(wildcard *.h)

LIBDIR  = /usr/local/lib
INCDIR = /usr/local/include

.PHONY: all clean install uninstall

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -shared $(OBJS) -o $(TARGET) 

%.o: %.c
	$(CC) $(CFLAGS) -fpic -c $< -o $@

install: all
	install -d $(LIBDIR)
	install -d $(INCDIR)
	install -m 755 $(TARGET) $(LIBDIR)
	install -m 644 $(HEADERS) $(INCDIR)

uninstall:
	rm -f $(LIBDIR)/$(TARGET)
	rm -f $(addprefix $(INCDIR)/,$(HEADERS))

clean: 
	rm -f $(OBJS) $(TARGET)




