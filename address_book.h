#ifndef ADDRESS_BOOK_H
#define ADDRESS_BOOK_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct AddressBook
{
    char *name;
    char *surname;
    char *email;
    char *phone_number;
    struct AddressBook *next;
} AddressBook;

void display_all_records(AddressBook *book);
int add_new_address(AddressBook **book, AddressBook temp);
int add_new_addr_pos(AddressBook **book, AddressBook temp, int pos);
void delete_address_pos(AddressBook **book, int pos);
void delete_address_book(AddressBook **book);
AddressBook *find_pos_address(AddressBook *book, int pos);
int find_address(AddressBook *book, char *string, AddressBook **results, int max_results);
void load_addresses(FILE *file, AddressBook **book);

#endif