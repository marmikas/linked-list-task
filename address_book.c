#include "address_book.h"

static void append_node(AddressBook **book, AddressBook *new_node);
static AddressBook *parse_csv(char *line);

void load_addresses(FILE *file, AddressBook **book)
{
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), file) != NULL)
    {
        AddressBook *node = NULL;

        // Empty line check
        if (strcmp(buffer, "\n") == 0)
        {
            continue;
        }

        // Parse the file
        node = parse_csv(buffer);

        // If it's not NULL - append
        if (node != NULL)
        {
            append_node(book, node);
        }
    }
}

static void append_node(AddressBook **book, AddressBook *new_node)
{
    // If there are no linked list elements, add the new_node
    if (*book == NULL)
    {
        *book = new_node;
        return;
    }

    // Store the last element of the linked list in current
    AddressBook *current = *book;
    while (current->next != NULL)
    {
        current = current->next;
    }
    // Add new node to last element
    current->next = new_node;
}

static AddressBook *parse_csv(char *line)
{
    char *name = strtok(line, ",");
    char *surname = strtok(NULL, ",");
    char *email = strtok(NULL, ",");
    char *phone = strtok(NULL, "\n");

    if (name == NULL || surname == NULL || email == NULL || phone == NULL)
        return NULL;

    AddressBook *node = malloc(sizeof(AddressBook));
    if (node == NULL)
        return NULL;

    snprintf(node->name, sizeof(node->name), "%s", name);
    snprintf(node->surname, sizeof(node->surname), "%s", surname);
    snprintf(node->email, sizeof(node->email), "%s", email);
    snprintf(node->phone_number, sizeof(node->phone_number), "%s", phone);

    node->next = NULL;
    return node;
}

void display_all_records(AddressBook *book)
{

    printf("%-4s %-15s %-15s %-30s %-15s\n", "Pos", "Name", "Surname", "Email", "Phone");
    printf("---- --------------- --------------- ------------------------------ ---------------\n");
    int pos = 1;
    while (book != NULL)
    {

        printf("%-4d %-15s %-15s %-30s %-15s\n", pos, book->name, book->surname, book->email, book->phone_number);
        pos++;
        book = book->next;
    }
}

int add_new_address(AddressBook **book, AddressBook temp)
{

    AddressBook *new_node = create_node(temp);
    if (new_node == NULL)
    {
        return 1;
    }

    new_node->next = NULL;

    append_node(book, new_node);
    return 0;
}

int add_new_addr_pos(AddressBook **book, AddressBook temp, int pos)
{
    if (pos < 1)
    {
        fprintf(stderr, "Position cannot be negative!\n");
        return 1;
    }
    AddressBook *new_node = create_node(temp);
    if (new_node == NULL)
    {
        return 1;
    }

    new_node->next = NULL;

    if (pos - 1 == 0)
    {
        new_node->next = *book;
        *book = new_node;
        return 0;
    }

    AddressBook *current = *book;
    for (int i = 0; i < pos - 2; i++)
    {
        if (current == NULL)
        {
            fprintf(stderr, "Position out of range\n");
            free(new_node);
            return 1;
        }
        current = current->next;
    }

    if (current == NULL)
    {
        fprintf(stderr, "Position out of range\n");
        free(new_node);
        return 1;
    }

    new_node->next = current->next;
    current->next = new_node;

    return 0;
}

void delete_address_book(AddressBook **book)
{
    AddressBook *current = *book;
    AddressBook *next;

    while (current != NULL)
    {
        next = current->next;
        free(current);
        current = next;
    }

    *book = NULL;
}

int delete_address_pos(AddressBook **book, int pos)
{
    if (*book == NULL || pos < 1)
    {
        fprintf(stderr, "Invalid position!");
        return 1;
    }

    AddressBook *node_to_delete;

    if (pos == 1)
    {
        node_to_delete = *book;
        *book = node_to_delete->next;
    }
    else
    {
        AddressBook *current = *book;
        for (int i = 1; i < pos - 1; i++)
        {
            if (current == NULL)
            {
                printf("Position out of range\n");
                return 1;
            }
            current = current->next;
        }
        if (current == NULL || current->next == NULL)
        {
            printf("Position out of range\n");
            return 1;
        }
        node_to_delete = current->next;
        current->next = node_to_delete->next;
    }

    free(node_to_delete);

    return 0;
}

AddressBook *find_pos_address(AddressBook *book, int pos)
{
    if (book == NULL || pos < 1)
        return NULL;

    AddressBook *current = book;

    for (int i = 1; i < pos; i++)
    {
        if (current == NULL)
        {
            return NULL;
        }
        current = current->next;
    }

    return current;
}

int find_address(AddressBook *book, char *string, AddressBook **results, int max_results)
{
    if (book == NULL || string == NULL || results == NULL)
        return 0;

    int count = 0;
    AddressBook *current = book;

    while (current != NULL && count < max_results)
    {
        if (!strcasecmp(string, current->name) || !strcasecmp(string, current->surname) || !strcasecmp(string, current->email) || !strcasecmp(string, current->phone_number))
        {
            results[count] = current;
            count++;
        }
        current = current->next;
    }

    return count;
}

AddressBook *create_node(AddressBook temp)
{
    AddressBook *new_node = malloc(sizeof(AddressBook));
    if (new_node == NULL)
    {
        perror("malloc");
        return NULL;
    }

    *new_node = temp;
    new_node->next = NULL;

    return new_node;
}