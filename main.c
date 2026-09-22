#include "address_book.h"
#include <sys/types.h>

static void get_home_path(char *home, size_t path_size, const char *file_name);
static void address_input(AddressBook **book);
static AddressBook get_input();
static int position(void);
static int options(void);
static int read_line(char *buf, size_t size);

int main(void)
{
    AddressBook *book = NULL;
    char path[256];

    get_home_path(path, sizeof(path), "addresses.csv");

    FILE *file = fopen(path, "r");

    if (file == NULL)
    {
        fprintf(stderr, "Could not open %s.\n", path);
        return 1;
    }

    printf("File found at: %s\n", path);

    load_addresses(file, &book);

    // display_all_records(book);

    int num = 0;
    while (num != 8)
    {

        num = options();

        switch (num)
        {
        case 1:
        {
            system("clear");
            display_all_records(book);
            break;
        }

        case 2:
        {
            system("clear");
            printf("Add new address                     - 2 \n");
            address_input(&book);
            break;
        }
        case 3:
        {
            system("clear");
            printf("Add new address with position       - 3 \n");
            int pos = position();
            if (pos == -1)
            {
                fprintf(stderr, "Error: position() failed.\n");
                break;
            }

            AddressBook temp = get_input();
            add_new_addr_pos(&book, temp, pos);
            break;
        }

        case 4:
        {
            system("clear");
            printf("Delete address with position        - 4 \n");
            int pos = position();
            if (pos == -1)
            {
                fprintf(stderr, "Error: position() failed.\n");
                break;
            }

            delete_address_pos(&book, pos);
            break;
        }

        case 5:
        {
            system("clear");
            printf("Delete whole address book           - 5 \n");
            delete_address_book(&book);
            break;
        }

        case 6:
        {
            system("clear");
            printf("Find address by position            - 6 \n");
            int pos = position();
            AddressBook *found = find_pos_address(book, pos);

            if (found == NULL)
            {
                fprintf(stderr, "No address at that position.\n");
                break;
            }
            else
            {
                printf("\n-----Address record of No.%d-----\n", pos);
                printf("Name: %s\n", found->name);
                printf("Surname: %s\n", found->surname);
                printf("Email: %s\n", found->email);
                printf("Phone number: %s\n", found->phone_number);
                break;
            }
        }
        case 7:
        {
            system("clear");
            printf("Find adddress by keyword            - 7 \n");
            AddressBook *matches[100];
            char string[50];
            printf("Enter a keyword: ");
            read_line(string, sizeof(string));
            int n = find_address(book, string, matches, 100);

            if (n == 0)
            {
                fprintf(stderr, "No address found.\n");
                break;
            }
            else
            {
                for (int i = 0; i < n; i++)
                {
                    printf("\n-----Address record of %s-----\n", string);
                    printf("Name: %s\n", matches[i]->name);
                    printf("Surname: %s\n", matches[i]->surname);
                    printf("Email: %s\n", matches[i]->email);
                    printf("Phone number: %s\n", matches[i]->phone_number);
                    printf("\n");
                }
                break;
            }
        }

        default:
        {
            break;
        }
        }
    }

    delete_address_book(&book);
    fclose(file);
    return 0;
}

static void get_home_path(char *path, size_t path_size, const char *filename)
{
    char *home_dir = getenv("HOME");

    if (home_dir == NULL)
    {
        fprintf(stderr, "HOME environment variable not set\n");
        exit(1);
    }

    int written = snprintf(path, path_size, "%s/%s", home_dir, filename);
    if (written < 0 || (size_t)written >= path_size)
    {
        fprintf(stderr, "Path too long for buffer.\n");
        exit(1);
    }
}

static int options(void)
{
    int num;
    int result;
    int c;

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

    while ((c = getchar()) != '\n' && c != EOF)
        ;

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

AddressBook get_input()
{
    char name[50], surname[50], email[50], phone_number[32];

    printf("Enter a name: ");
    read_line(name, sizeof(name));

    printf("Enter a surname: ");
    read_line(surname, sizeof(surname));

    printf("Enter an email address: ");
    read_line(email, sizeof(email));

    printf("Enter a phone number: ");
    read_line(phone_number, sizeof(phone_number));

    AddressBook temp;
    temp.name = strdup(name);
    temp.surname = strdup(surname);
    temp.email = strdup(email);
    temp.phone_number = strdup(phone_number);
    temp.next = NULL;

    return temp;
}

static int position(void)
{
    int pos;
    int result;
    int c;

    printf("Enter position: ");
    result = scanf("%d", &pos);

    while ((c = getchar()) != '\n' && c != EOF)
        ;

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

static int read_line(char *buf, size_t size)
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
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }

    return 0;
}