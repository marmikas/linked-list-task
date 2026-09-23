
#include "interface.h"

int options(void)
{
    int num;
    int result;

    printf("\nOptions: \n");
    printf("Display all records                 - 1 \n");
    printf("Add new address                     - 2 \n");
    printf("Add new address with position       - 3 \n");
    printf("Delete address with position        - 4 \n");
    printf("Delete whole address book           - 5 \n");
    printf("Find address by position            - 6 \n");
    printf("Find adddress by keyword            - 7 \n");
    printf("Exit                                - 8 \n");

    printf("\nEnter option number: ");
    result = scanf("%d", &num);

    flush_input();

    if (result != 1)
    {
        fprintf(stderr, "Invalid input, please enter a number.\n");
        return -1;
    }

    if (num < 1 || num > 8)
    {
        fprintf(stderr, "No such option!\n");
        return -1;
    }

    return num;
}

void address_input(AddressBook **book)
{
    AddressBook temp = get_input();

    add_new_address(book, temp);
}

AddressBook get_input(void)
{
    AddressBook temp;

    printf("Enter a name: ");
    read_line(temp.name, sizeof(temp.name));

    printf("Enter a surname: ");
    read_line(temp.surname, sizeof(temp.surname));

    printf("Enter an email address: ");
    read_line(temp.email, sizeof(temp.email));

    printf("Enter a phone number: ");
    read_line(temp.phone_number, sizeof(temp.phone_number));

    temp.next = NULL;
    return temp;
}

int position(void)
{
    int pos;
    int result;

    printf("Enter position: ");
    result = scanf("%d", &pos);

    flush_input();

    if (result != 1)
    {
        fprintf(stderr, "Invalid input, please enter a number!\n");
        return -1;
    }

    if (pos < 1)
    {
        fprintf(stderr, "Position must be 1 or greater!\n");
        return -1;
    }

    return pos;
}

int read_line(char *buf, size_t size)
{
    if (fgets(buf, size, stdin) == NULL)
    {
        buf[0] = '\0';
        return -1;
    }

    char *newline = strchr(buf, '\n');
    if (newline != NULL)
    {
        *newline = '\0';
    }
    else
    {
        flush_input();
    }

    return 0;
}

void flush_input(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

void print_address(const AddressBook *address, const char *header)
{
    printf("\n-----%s-----\n", header);
    printf("Name: %s\n", address->name);
    printf("Surname: %s\n", address->surname);
    printf("Email: %s\n", address->email);
    printf("Phone number: %s\n", address->phone_number);
}