#ifndef INTERFACE_H
#define INTERFACE_H
#include "address_book.h"
int options(void);
void address_input(AddressBook **book);
AddressBook get_input(void);
int position(void);
int read_line(char *buf, size_t size);
void flush_input(void);
void print_address(const AddressBook *address, const char *header);

#endif