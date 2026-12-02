# Linked List Address Book

## Purpose

This is a C command-line address book that stores contact records in a singly linked list. Each record contains a name, surname, email address, phone number, and a pointer to the next record.

## Project structure

```text
linked-list-task/
src/                 # Interactive menu and user input
  main.c
  interface.c/.h
lib/                 # Linked-list implementation
  address_book.c/.h
addresses.csv         # Example contact data
Makefile              # Builds the library and application
```

The `lib/` directory is compiled into the shared library `libaddrbook.so`. The application in `src/` links against this library.

## How it works

At startup, `main.c` loads contacts from `addresses.csv` into memory. It then displays a menu that lets the user:

- Display all contacts.
- Add a contact at the end or at a chosen position.
- Delete a contact by position or clear the entire list.
- Find a contact by position or by an exact, case-insensitive match against the name, surname, email, or phone number.

The linked-list functions are implemented in `lib/address_book.c`. 

Each node points to the next node; the list ends when `next` is `NULL`. Adding or deleting a record changes these pointers. Dynamically allocated nodes are released with `free()`, and `delete_address_book()` frees the entire list before the program exits.

`src/interface.c` handles menu choices and reads user input. `src/main.c` connects the interface to the address-book functions and handles `SIGINT` and `SIGTERM` by requesting a clean exit.

## Build and run

Build from the project directory:

```bash
make
```

Run the application:

```bash
./address_book
```

Clean generated build files:

```bash
make clean
```
