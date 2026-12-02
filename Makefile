TARGET = address_book
.PHONY: all lib src clean install uninstall

all: lib src
	ln -sf src/$(TARGET) $(TARGET)

lib: 
	$(MAKE) -C lib

src: 
	$(MAKE) -C src


install:
	$(MAKE) -C lib install
	$(MAKE) -C src install

uninstall:
	$(MAKE) -C lib uninstall
	$(MAKE) -C src uninstall

clean: 
	$(MAKE) -C lib clean
	$(MAKE) -C src clean
	rm -rf $(TARGET)

